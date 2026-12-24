/* Writes the splash's AICAflow sound, aicaflow/shz_splash_sound_assets.c and .h:
 *
 *   shz_splash_sound OUT.c OUT.h [MIX.wav]
 *
 * A motor that spins up as the points gather, then a clunk and a ring as the logo locks into place, 2.9 s after the
 * splash's first frame. It is synthesised here, the same every build (no outside noise source), as two samples,
 * 22050 Hz mono, AICA ADPCM:
 *
 *   the motor, 0 to 2.96 s: a band-limited sawtooth from 55 Hz up to 935 Hz with a gear whine on top, its brushes
 *     fluttering faster as it spins up, louder towards the lock, then cut off in 60 ms;
 *   the lock, from the lock on, 2 s: a low thump falling from 135 Hz to 45 Hz, a click, and a ring on the motor's
 *     top pitch and two partials above it, dying away over the ripple and the fade.
 *
 * Each is a flow of its own, one note, on one bank of both samples: the splash starts the motor at its first frame
 * and the lock when the logo locks, so the clunk lands on the lock even when the pad holds the points back. MIX.wav,
 * if given, is the two at the default timing, 16-bit, to listen to.
 *
 * Build it with a host compiler against AICAforge's compiler and AICAflow's format (splash/Makefile, make
 * sound-assets). */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <aicaflow/codec.h>

#include "afx_compile_c.h"
#include "afx_sample_c.h"

#define RATE 22050u
#define LOCK 2.9           /* seconds from the first frame: the splash's INTRO_S + GATHER_S */
#define MOTOR_S (LOCK + 0.06)
#define LOCK_TAIL_S 2.0
#define PEAK 0.8           /* of full scale, the louder of the two together */
#define TICK_RATE 1000u
#define DISDL 14u          /* the direct level, 15 loudest, 3 dB a step */
#define PI 3.14159265358979323846

/* A piecewise-linear envelope through N points (x, y), held flat outside them. */
static double envelope(double x, const double (*points)[2], unsigned n) {
    if (x <= points[0][0])
        return points[0][1];
    for (unsigned i = 1; i < n; ++i)
        if (x <= points[i][0])
            return points[i - 1][1] + (points[i][1] - points[i - 1][1]) * (x - points[i - 1][0]) /
                                          (points[i][0] - points[i - 1][0]);
    return points[n - 1][1];
}

/* Gaussian noise from xorshift32 and Box-Muller: the same everywhere. */
static uint32_t seed = 41u;
static double uniform(void) {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return ((double)(seed >> 8) + 0.5) / 16777216.0;
}
static double gaussian(void) { return sqrt(-2.0 * log(uniform())) * cos(2.0 * PI * uniform()); }

/* The motor at sample N, its phases carried in P (the motor's, the flutter's). */
static double motor(unsigned n, double *p) {
    static const double level[][2] = { { 0, 0 }, { 0.5, 0.25 }, { 1.0, 0.3 }, { LOCK - 0.02, 1.0 }, { LOCK + 0.06, 0 } };
    const double t = (double)n / RATE;
    double g = (t - 1.0) / (LOCK - 1.0);
    g = g < 0 ? 0 : g > 1 ? 1 : g;
    const double gi = pow(g, 2.2); /* the gather, eased in: it speeds up towards the lock */
    p[0] += 2.0 * PI * (t < LOCK ? 55.0 * (1.0 + 16.0 * gi) : 55.0 * 17.0) / RATE;
    p[1] += 2.0 * PI * (6.0 + 30.0 * gi) / RATE;
    double saw = 0;
    for (int k = 1; k <= 8; ++k)
        saw += sin(k * p[0]) / k;
    const double whine = 0.5 * sin(3.0 * p[0]) + 0.25 * sin(7.02 * p[0]);
    const double flutter = 1.0 + 0.15 * sin(p[1]);
    return (0.35 * saw + whine * (0.15 + 0.6 * gi)) * flutter * envelope(t, level, 5);
}

/* The lock at sample N from the lock, the thump's phase carried in P. */
static double lock(unsigned n, double *p) {
    static const double ring_level[][2] = { { 0, 1 }, { 4.2 - LOCK, 1 }, { 4.85 - LOCK, 0 } };
    static const double ring_hz[3] = { 935.0, 935.0 * 2.01, 935.0 * 3.0 }, ring_amp[3] = { 0.5, 0.25, 0.12 };
    const double dt = (double)n / RATE;
    *p += 2.0 * PI * (90.0 * exp(-18.0 * dt) + 45.0) / RATE;
    const double thump = sin(*p) * exp(-9.0 * dt);
    const double click = gaussian() * exp(-120.0 * dt);
    double ring = 0;
    for (int k = 0; k < 3; ++k)
        ring += sin(2.0 * PI * ring_hz[k] * dt) * ring_amp[k];
    ring *= exp(-1.4 * dt) * envelope(dt, ring_level, 3);
    return 1.1 * thump + 0.35 * click + 0.55 * ring;
}

static void put16(uint8_t *p, int16_t v) {
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)((uint16_t)v >> 8);
}

static uint8_t *to_pcm16(const double *x, unsigned frames, double scale) {
    uint8_t *out = malloc(2u * frames);
    for (unsigned i = 0; out && i < frames; ++i) {
        double v = x[i] * scale * 32767.0;
        v = v > 32767.0 ? 32767.0 : v < -32768.0 ? -32768.0 : v;
        put16(out + 2u * i, (int16_t)lround(v));
    }
    return out;
}

/* OCT/FNS for a playback ratio, 1 = the sample's frames at 44.1 kHz. */
static uint16_t ratio_word(double ratio) {
    int octave = (int)floor(log2(ratio));
    int fns = (int)lround(1024.0 * (ratio / pow(2.0, octave) - 1.0));
    if (fns > 1023) {
        octave += 1;
        fns = 0;
    }
    return (uint16_t)(((octave & 15) << 11) | fns);
}

/* One flow: the note of SETUP at tick 0, held for FRAMES. */
static int compile(const afx_c_zone_t *zones, unsigned setup, unsigned frames, afx_c_output_t *out) {
    const uint32_t end = (uint32_t)((uint64_t)frames * TICK_RATE / RATE) + 20u;
    afx_c_event_t events[2] = {
        { .tick = 0, .order = 0, .opcode = AFX_OP_NOTE, .channel = 0, .setup = (uint16_t)setup,
          .mask = 1u << AFX_FIELD_PITCH | 1u << AFX_FIELD_DIRECT | 1u << AFX_FIELD_MIX },
        { .tick = end, .order = 1, .opcode = AFX_OP_KEYOFF, .channel = 0 },
    };
    events[0].fields[AFX_FIELD_PITCH] = ratio_word((double)RATE / 44100.0);
    events[0].fields[AFX_FIELD_DIRECT] = (uint16_t)(DISDL << 8); /* centred */
    events[0].fields[AFX_FIELD_MIX] = 0x20u;                     /* full level, no filter */
    return afx_c_compile_events(events, 2, end, TICK_RATE, zones, 2, out);
}

static void array(FILE *f, const char *name, const uint8_t *data, uint32_t bytes) {
    fprintf(f, "alignas(32) const uint8_t %s[%u] = {", name, bytes);
    for (uint32_t i = 0; i < bytes; ++i)
        fprintf(f, "%s0x%02x,", i % 16 ? " " : "\n    ", data[i]);
    fprintf(f, "\n};\n");
}

static int write_wav(const char *path, const double *a, unsigned na, const double *b, unsigned nb, unsigned at,
                     double scale) {
    const unsigned frames = at + nb > na ? at + nb : na;
    double *mix = calloc(frames, sizeof(double));
    if (!mix)
        return 1;
    for (unsigned i = 0; i < na; ++i)
        mix[i] += a[i];
    for (unsigned i = 0; i < nb; ++i)
        mix[at + i] += b[i];
    uint8_t *pcm = to_pcm16(mix, frames, scale);
    free(mix);
    FILE *f = fopen(path, "wb");
    if (!pcm || !f) {
        free(pcm);
        if (f)
            fclose(f);
        return 1;
    }
    uint8_t h[44] = "RIFF....WAVEfmt ";
    const uint32_t data = 2u * frames, words[] = { 36u + data, 16u, 1u | 1u << 16, RATE, RATE * 2u, 2u | 16u << 16 };
    memcpy(h + 4, &words[0], 4);
    memcpy(h + 16, &words[1], 4);
    memcpy(h + 20, &words[2], 4);
    memcpy(h + 24, &words[3], 4);
    memcpy(h + 28, &words[4], 4);
    memcpy(h + 32, &words[5], 4);
    memcpy(h + 36, "data", 4);
    memcpy(h + 40, &data, 4);
    const int ok = fwrite(h, 1, 44, f) == 44 && fwrite(pcm, 1, data, f) == data;
    free(pcm);
    return fclose(f) != 0 || !ok;
}

int main(int argc, char **argv) {
    if (argc != 3 && argc != 4) {
        fprintf(stderr, "usage: shz_splash_sound OUT.c OUT.h [MIX.wav]\n");
        return 2;
    }
    const unsigned motor_frames = (unsigned)lround(MOTOR_S * RATE), lock_frames = (unsigned)lround(LOCK_TAIL_S * RATE);
    const unsigned lock_at = (unsigned)lround(LOCK * RATE);
    /* The AICA plays at most 65535 frames of a sample (its loop end is 16 bits). */
    if (motor_frames > 65535u || lock_frames > 65535u) {
        fprintf(stderr, "shz_splash_sound: a sample is longer than 65535 frames\n");
        return 1;
    }
    double *a = malloc(motor_frames * sizeof(double)), *b = malloc(lock_frames * sizeof(double));
    if (!a || !b)
        return 1;
    double motor_phase[2] = { 0, 0 }, lock_phase = 0;
    for (unsigned i = 0; i < motor_frames; ++i)
        a[i] = motor(i, motor_phase);
    for (unsigned i = 0; i < lock_frames; ++i)
        b[i] = lock(i, &lock_phase);
    /* One scale for both, from the peak of the two together at the default timing. */
    double peak = 0;
    for (unsigned i = 0; i < (lock_at + lock_frames > motor_frames ? lock_at + lock_frames : motor_frames); ++i) {
        const double v = (i < motor_frames ? a[i] : 0) + (i >= lock_at && i - lock_at < lock_frames ? b[i - lock_at] : 0);
        peak = fabs(v) > peak ? fabs(v) : peak;
    }
    const double scale = PEAK / peak;

    uint8_t *pcm[2] = { to_pcm16(a, motor_frames, scale), to_pcm16(b, lock_frames, scale) };
    const unsigned frames[2] = { motor_frames, lock_frames };
    uint8_t *coded[2] = { 0 };
    uint32_t coded_bytes[2] = { 0 };
    afx_c_zone_t zones[2];
    memset(zones, 0, sizeof(zones));
    for (unsigned k = 0; k < 2; ++k) {
        uint8_t format;
        if (!pcm[k] || afx_c_encode_sample(pcm[k], frames[k], 0, AFX_ADPCM, &coded[k], &coded_bytes[k], &format) ||
            format != AFX_ADPCM) {
            fprintf(stderr, "shz_splash_sound: sample %u did not encode\n", k);
            return 1;
        }
        zones[k].sample = (afx_c_sample_t){ coded[k], coded_bytes[k], frames[k], AFX_ADPCM, 69, 0, 0,
                                            (uint16_t)(frames[k] - 1u), 0, RATE };
        zones[k].key_max = 127;
        zones[k].velocity_max = 127;
        /* Attack at once, no decay; a quick release. */
        zones[k].setup_mask = 1u << AFX_FIELD_ENV_AD | 1u << AFX_FIELD_ENV_DR;
        zones[k].setup[AFX_FIELD_ENV_AD] = 31u;
        zones[k].setup[AFX_FIELD_ENV_DR] = (uint16_t)(0x3c00u | 20u);
    }
    afx_c_output_t out[2] = { { 0 }, { 0 } };
    for (unsigned k = 0; k < 2; ++k)
        if (compile(zones, k, frames[k], &out[k])) {
            fprintf(stderr, "shz_splash_sound: flow %u did not compile\n", k);
            return 1;
        }
    if (out[0].afb_bytes != out[1].afb_bytes || memcmp(out[0].afb, out[1].afb, out[0].afb_bytes)) {
        fprintf(stderr, "shz_splash_sound: the two flows' banks differ\n");
        return 1;
    }

    FILE *c = fopen(argv[1], "w"), *h = fopen(argv[2], "w");
    if (!c || !h) {
        fprintf(stderr, "shz_splash_sound: cannot write the output\n");
        return 1;
    }
    static const char note[] = "/* Generated by splash/tools/shz_splash_sound.c (make sound-assets); do not edit. */\n";
    fprintf(h, "%s#ifndef SHZ_SPLASH_SOUND_ASSETS_H\n#define SHZ_SPLASH_SOUND_ASSETS_H\n\n#include <stdint.h>\n\n", note);
    fprintf(h, "/* One bank of both samples, and a flow of one note for each. */\n");
    fprintf(h, "extern const uint8_t shz_splash_sound_bank[%u];\n", out[0].afb_bytes);
    fprintf(h, "extern const uint8_t shz_splash_sound_motor[%u];\n", out[0].afx_bytes);
    fprintf(h, "extern const uint8_t shz_splash_sound_lock[%u];\n\n#endif\n", out[1].afx_bytes);
    fprintf(c, "%s#include \"shz_splash_sound_assets.h\"\n\n#include <stdalign.h>\n\n", note);
    array(c, "shz_splash_sound_bank", out[0].afb, out[0].afb_bytes);
    fprintf(c, "\n");
    array(c, "shz_splash_sound_motor", out[0].afx, out[0].afx_bytes);
    fprintf(c, "\n");
    array(c, "shz_splash_sound_lock", out[1].afx, out[1].afx_bytes);
    const int bad = fclose(c) != 0 || fclose(h) != 0;
    if (bad || (argc == 4 && write_wav(argv[3], a, motor_frames, b, lock_frames, lock_at, scale))) {
        fprintf(stderr, "shz_splash_sound: cannot write the output\n");
        return 1;
    }
    printf("shz_splash_sound: motor %u frames, lock %u frames, ADPCM %u + %u bytes; bank %u bytes, flows %u + %u\n",
           motor_frames, lock_frames, coded_bytes[0], coded_bytes[1], out[0].afb_bytes, out[0].afx_bytes,
           out[1].afx_bytes);
    for (unsigned k = 0; k < 2; ++k) {
        afx_c_output_free(&out[k]);
        free(coded[k]);
        free(pcm[k]);
    }
    free(a);
    free(b);
    return 0;
}
