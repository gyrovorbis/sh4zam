/* The SH4ZAM splash: see include/sh4zam/shz_splash.h.
 *
 * A point is a block of the logo (step x step pixels, 2 x 2 in the small "POWERED BY SH4ZAM" line; the blocks come
 * from shz_splash_points.c) with a home on the logo's plane, z = 0, and an orbit in a cloud of chaos: clumps that
 * turn as one, streams that flow along arcs, and loose points from the centre out to a few flung far, each loose one
 * on an orbit of its own (axis up to TILT from the vertical, speed, phase, some backwards, ellipses, bobbing). The
 * axes lean upwards, so the cloud as a whole still turns about the vertical and swings towards and away from the
 * camera; its height is STRETCH times its width (make_orbits says more). The orbits are worked out once, as the
 * splash begins, from a generator with a fixed seed (the same every run), into a table (memalign, 48 bytes a point,
 * freed at the end); each frame a point's place is its centre plus cos and sin of its angle times its two radii (one
 * FSCA). One number, the gather g (0 the cloud, 1 the logo), moves every point: each sets off at a delay of its own,
 * from the logo's centre outwards with some noise, flies eased (smoothstep) with turbulence that is strongest
 * mid-flight, and grows from a star's size to its block's on the way. The view (XMTRX) turns about the logo's
 * centre, and the camera comes in from further back as the points gather. When the logo is whole a ripple runs out
 * from its centre once.
 *
 * The picture is Sonic Adventure's: its art's palette and PRS stream (shz_splash_logo.h) unpacked into the same
 * 512 x 256 RGB565 texture (256 KiB of VRAM for the splash's length), every point a sprite textured with its block of
 * it (modulated and offset for the fades), landing where Sonic Adventure draws the art, 300 x 200 about the screen's
 * centre, on black. At rest (the ripple run, the view's turn sprung back) the art crossfades in as one quad drawn as
 * Sonic Adventure draws it (CROSSFADE_S, the translucent list), which then holds alone: the sprites' 16-bit texture
 * coordinates are a texel or so off at the art's right and bottom, the quad is exact.
 *
 * Units: one art pixel is one world unit; the camera stands at a distance where one is SCALE_480 screen pixels on a
 * 480-line screen, the art centred.
 *
 * The TA: a textured sprite takes about 108 bytes of the vertex buffer (7212 of them and their headers took 760 KiB
 * on the console), so step 3 needs a 1 MiB buffer and step 4 (4397 points) fits 512 KiB. */
#include <sh4zam/shz_splash.h>
#include <sh4zam/shz_sh4zam.h>

#include "shz_splash_logo.h"
#include "shz_splash_points.h"

#include <arch/timer.h>
#include <dc/maple.h>
#include <dc/maple/controller.h>
#include <dc/pvr.h>
#include <dc/video.h>

#include <malloc.h>
#include <stdalign.h>
#include <stddef.h>
#include <stdlib.h>

#define BATCH 32u /* points computed, then put through XMTRX, at a time */

/* Times, in seconds. */
#define FADE_IN_S 0.5f
#define INTRO_S 0.7f    /* the cloud alone, before it gathers */
#define GATHER_S 2.2f   /* cloud to whole logo, undisturbed: the logo locks at INTRO_S + GATHER_S */
#define SPREAD 1.2f     /* the points' delays span this much of g * (1 + SPREAD): each flies GATHER_S / 2.2 */
#define HOLD_S 1.2f     /* the whole logo at least this long before it fades by itself */
#define SHORTEST_S 4.2f /* nor before this */
#define QUIET_S 1.5f    /* nor while the pad was played this recently */
#define CAP_S 30.0f     /* nor after this, however the pad is played, once ready */
#define FADE_OUT_S 0.6f
#define RIPPLE_S 1.2f
#define CROSSFADE_S 0.3f /* the landed points to the art as one quad */

/* The picture. */
#define FOV 1.0471976f     /* 60 degrees, vertical */
#define SCALE_480 0.78125f /* screen pixels an art pixel, on a 480-line screen: 300 x 200, as Sonic Adventure */
#define OVERLAP 1.04f      /* a block's sprite (and its texels) this much wider than the block: no seams */
#define STAR 1.2f          /* a point's size in the cloud, of its block's */
#define RADIUS 288.0f      /* the cloud's body, across; a few points are flung out to FLUNG_OUT times it */
#define STRETCH 1.08f      /* its height, of its width */
#define SPIN 0.8f          /* the cloud's turn, radians a second: a point's own speed is a multiple */
#define CLUMPS 24u         /* clumps: points about a centre, turning together */
#define STREAMS 9u         /* streams: points along an arc, flowing along it */
#define IN_CLUMPS 0.40f    /* of all the points */
#define IN_STREAMS 0.25f
#define FLUNG 0.03f        /* of all the points: far out */
#define FLUNG_OUT 2.0f
#define TILT 1.2f          /* an orbit's axis at most this far from the vertical, radians */
#define RETROGRADE 0.10f   /* the loose points' orbits going backwards, of them */
#define ELLIPSES 0.35f     /* the loose points' orbits flattened to an ellipse, of them */
#define WOBBLES 0.4f       /* the loose points' orbits that bob up and down, twice a turn, of them */
#define SEED 0x5348345au   /* the orbits' generator's */
#define FAR_DIM 0.45f      /* the cloud's far half this much nearer the background: its turn reads in depth */
#define TURBULENCE 27.0f
#define DOLLY 0.5f         /* the camera this much further back while the cloud is loose */
#define RIPPLE 28.0f       /* its height at its start, world units: ~5 % of the camera's distance */
#define RIPPLE_SPEED 180.0f /* art units a second, as its wave: the same against the logo at any SCALE_480 */
#define RIPPLE_WAVE 0.05f  /* radians a world unit */
#define NEAR_W 24.0f       /* no point nearer (in w) than this is drawn */
#define TAU 6.2831853f

/* The art's texture, as Sonic Adventure builds it: the art in the left 384 columns of a 512 x 256 RGB565 one (the
 * rest black), drawn with U to 192/256 and V to 255/256 of it, bilinear. */
#define TEX_W 512u
#define TEX_H 256u
#define TEX_V_SPAN (255.0f / 256.0f)
/* The splash's own background: black, as Sonic Adventure's (its art's own surround is black). */
#define BACKGROUND 0x000000u

/* Vertex buffer bytes a point, with the sprite headers: 108 measured, and a margin. */
#define VERTEX_BYTES_A_POINT 112u

/* A point's orbit: its centre on the axis (and its speed, 16-bit angle units a second of the cloud's turn), its two
 * radii (and its phase, in the same units), the second along axis x first (and its bob, world units). */
typedef struct {
    float cx, cy, cz, speed;
    float ux, uy, uz, phase;
    float vx, vy, vz, bob;
} orbit_t;

/* The points: their orbits and their blocks of the art. */
typedef struct {
    orbit_t *orbits;
    const uint8_t *xy;
    unsigned points;
    shz_splash_cut_t cut;
} cloud_t;

/* The orbits' generator: xorshift32, a fixed seed; a number in [0, 1). */
static inline float next_unit(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return (float)(x >> 8) * (1.0f / 16777216.0f);
}

static inline uint32_t mix32(uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    return x ^ (x >> 16);
}

static inline float unit16(uint32_t x) { return (float)(x & 0xffffu) * (1.0f / 65536.0f); }

static uint32_t rgb_lerp(uint32_t a, uint32_t b, float t) {
    uint32_t out = 0;
    for (unsigned shift = 0; shift < 24; shift += 8) {
        const float c = shz_lerpf((float)((a >> shift) & 0xffu), (float)((b >> shift) & 0xffu), t);
        out |= (uint32_t)(c + 0.5f) << shift;
    }
    return out;
}

/* The texel times LIGHT plus BACKGROUND times 1 - LIGHT (modulate, offset colour): the base and offset colours. */
typedef struct {
    uint32_t base, offset;
} shade_t;

static shade_t shade(float light, uint32_t background) {
    const uint32_t grey = (uint32_t)(shz_saturatef(light) * 255.0f + 0.5f);
    return (shade_t){ 0xff000000u | grey << 16 | grey << 8 | grey,
                      0xff000000u | rgb_lerp(background, 0x000000u, shz_saturatef(light)) };
}

/* A sprite header, its colours set. */
static inline void put_header(const pvr_sprite_hdr_t *header, shade_t colour) {
    pvr_sprite_hdr_t *out = pvr_dr_target();
    *out = *header;
    out->argb = colour.base;
    out->oargb = colour.offset;
    pvr_dr_commit(out);
}

/* A texture coordinate in the TA's 16-bit form (a float's upper half), rounded to the nearest. */
static inline uint32_t uv16(float f) {
    union {
        float f;
        uint32_t u;
    } v = { f };
    return (v.u + 0x8000u) >> 16;
}

/* One opaque textured sprite: corners A left bottom, B left top, C right top, D right bottom (dz and D's U, V are
 * implied), texels U0..U1, V0..V1 (top to bottom), straight to the TA through the store queues, 64 bytes in two
 * lines. */
static inline void put_sprite(float x0, float y0, float x1, float y1, float z, uint32_t u0, uint32_t v0,
                              uint32_t u1, uint32_t v1) {
    float *a = pvr_dr_target();
    *(uint32_t *)a = PVR_CMD_VERTEX_EOL;
    a[1] = x0;
    a[2] = y1;
    a[3] = z;
    a[4] = x0;
    a[5] = y0;
    a[6] = z;
    a[7] = x1;
    pvr_dr_commit(a);
    uint32_t *b = pvr_dr_target();
    ((float *)b)[0] = y0;
    ((float *)b)[1] = z;
    ((float *)b)[2] = x1;
    ((float *)b)[3] = y1;
    b[4] = 0;
    b[5] = u0 << 16 | v1;
    b[6] = u0 << 16 | v0;
    b[7] = u1 << 16 | v0;
    pvr_dr_commit(b);
}

/* One vertex of a textured polygon strip, 32 bytes. */
static inline void put_vertex(bool last, float x, float y, float z, float u, float v, shade_t colour) {
    pvr_vertex_t *out = pvr_dr_target();
    out->flags = last ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
    out->x = x;
    out->y = y;
    out->z = z;
    out->u = u;
    out->v = v;
    out->argb = colour.base;
    out->oargb = colour.offset;
    pvr_dr_commit(out);
}

/* PRS (Sega's LZ77 variant): SRC (N bytes) into DST (CAP). False if it is cut short or would run past CAP. */
static bool prs_unpack(const uint8_t *src, size_t n, uint8_t *dst, size_t cap) {
    size_t in = 0, out = 0;
    unsigned bits = 0, left = 0;
#define PRS_BIT(b)                    \
    do {                              \
        if (!left) {                  \
            if (in >= n)              \
                return false;         \
            bits = src[in++];         \
            left = 8;                 \
        }                             \
        (b) = bits & 1u;              \
        bits >>= 1;                   \
        --left;                       \
    } while (0)
    for (;;) {
        unsigned bit;
        PRS_BIT(bit);
        if (bit) {
            if (in >= n || out >= cap)
                return false;
            dst[out++] = src[in++];
            continue;
        }
        size_t size;
        ptrdiff_t offset;
        PRS_BIT(bit);
        if (bit) {
            if (in + 2 > n)
                return false;
            const unsigned word = src[in] | (unsigned)src[in + 1] << 8;
            in += 2;
            if (!word)
                return true;
            offset = (ptrdiff_t)(word >> 3) - 0x2000;
            size = word & 7u;
            if (!size) {
                if (in >= n)
                    return false;
                size = (size_t)src[in++] + 1u;
            } else {
                size += 2u;
            }
        } else {
            unsigned hi, lo;
            PRS_BIT(hi);
            PRS_BIT(lo);
            size = (hi << 1 | lo) + 2u;
            if (in >= n)
                return false;
            offset = (ptrdiff_t)src[in++] - 0x100;
        }
        if ((size_t)-offset > out || size > cap - out)
            return false;
        for (; size; --size, ++out)
            dst[out] = dst[(ptrdiff_t)out + offset];
    }
#undef PRS_BIT
}

/* The art's texture into VRAM: the PRS stream unpacked into a passing buffer, then row by row through the palette
 * into TEX (TEX_W x TEX_H RGB565, the art at the left, the rest black). */
static int load_art(pvr_ptr_t tex) {
    const size_t pixels = SHZ_SPLASH_LOGO_WIDTH * SHZ_SPLASH_LOGO_HEIGHT;
    uint8_t *indices = memalign(32, pixels);
    if (!indices)
        return SHZ_SPLASH_NO_MEMORY;
    const bool ok = prs_unpack(shz_splash_art_prs, SHZ_SPLASH_ART_PRS_BYTES, indices, pixels);
    if (ok) {
        alignas(32) uint16_t row[TEX_W];
        shz_memset(row, 0, sizeof(row));
        for (unsigned y = 0; y < TEX_H; ++y) {
            if (y < SHZ_SPLASH_LOGO_HEIGHT) {
                const uint8_t *from = indices + y * SHZ_SPLASH_LOGO_WIDTH;
                for (unsigned x = 0; x < SHZ_SPLASH_LOGO_WIDTH; ++x)
                    row[x] = shz_splash_art_palette[from[x] < SHZ_SPLASH_ART_COLOURS ? from[x] : 0];
            } else {
                shz_memset(row, 0, sizeof(row));
            }
            pvr_txr_load(row, (uint8_t *)tex + y * sizeof(row), sizeof(row));
        }
    }
    free(indices);
    /* The stream is the library's own: it always unpacks. */
    return ok ? SHZ_SPLASH_OK : SHZ_SPLASH_NO_MEMORY;
}

typedef struct {
    float t, g, spin;          /* seconds shown, the gather, the cloud's turn (seconds of SPIN) */
    float yaw, pitch;          /* the pad's turn of the view */
    float burst;               /* seconds of burst left */
    float whole_at, played_at; /* when the logo was last whole, the pad last played */
    float fade_at;             /* when the fade began; < 0, not yet */
    bool whole, skip, ready;
} splash_state_t;

/* A phase's numbers, summed. */
typedef struct {
    uint32_t frames, late, late_work, points_max, ta_bytes_max, loose_frames;
    uint64_t work_us, work_max, wait_us, gap_max, render_max_ns, loose_work_us, loose_work_max;
    size_t ta_max;
} splash_sums_t;

/* The frame's inputs from every controller. */
typedef struct {
    float x, y, trigger;
    bool burst, skip, any;
} splash_pad_t;

/* Reads every controller. Presses count from the last call: HELD keeps the buttons down then. */
static splash_pad_t read_pad(uint32_t *held, bool interactive, bool skippable) {
    splash_pad_t pad = { 0 };
    uint32_t now = 0;
    MAPLE_FOREACH_BEGIN(MAPLE_FUNC_CONTROLLER, cont_state_t, st)
        now |= st->buttons;
        if (interactive) {
            float x = (float)st->joyx * (1.0f / 127.0f), y = (float)st->joyy * (1.0f / 127.0f);
            if (shz_fabsf(x) < 0.15f)
                x = 0.0f;
            if (shz_fabsf(y) < 0.15f)
                y = 0.0f;
            if (st->buttons & CONT_DPAD_LEFT)
                x = -1.0f;
            if (st->buttons & CONT_DPAD_RIGHT)
                x = 1.0f;
            if (st->buttons & CONT_DPAD_UP)
                y = -1.0f;
            if (st->buttons & CONT_DPAD_DOWN)
                y = 1.0f;
            if (shz_fabsf(x) > shz_fabsf(pad.x))
                pad.x = shz_clampf(x, -1.0f, 1.0f);
            if (shz_fabsf(y) > shz_fabsf(pad.y))
                pad.y = shz_clampf(y, -1.0f, 1.0f);
            float trigger = (float)(st->ltrig > st->rtrig ? st->ltrig : st->rtrig) * (1.0f / 255.0f);
            if (trigger < 0.06f)
                trigger = 0.0f;
            if (trigger > pad.trigger)
                pad.trigger = trigger;
        }
    MAPLE_FOREACH_END()
    const uint32_t pressed = now & ~*held;
    *held = now;
    pad.burst = interactive && (pressed & (CONT_B | CONT_X | CONT_Y));
    pad.skip = skippable && (pressed & (CONT_START | CONT_A));
    pad.any = pad.x != 0.0f || pad.y != 0.0f || pad.trigger != 0.0f || pad.burst;
    return pad;
}

/* The pad's turn: RATE radians a second while held; let go, it springs back. */
static float turn(float angle, float input, float rate, float dt, float limit) {
    if (input != 0.0f)
        angle = shz_clampf(angle + input * rate * dt, -limit, limit);
    else
        angle -= angle * shz_fminf(1.0f, 3.0f * dt);
    return angle;
}

/* A direction, even over the sphere. */
static shz_vec3_t random_direction(uint32_t *state) {
    const float y = shz_fmaf(2.0f, next_unit(state), -1.0f);
    const float across = shz_sqrtf_fsrra(shz_fmaxf(0.0f, shz_fmaf(-y, y, 1.0f)));
    const shz_sincos_t around = shz_sincosu16((uint16_t)(next_unit(state) * 65536.0f));
    return shz_vec3_init(across * around.cos, y, across * around.sin);
}

/* An orbit's axis: tilted from the vertical by up to TILT, towards any side; turned upwards, so with positive
 * speeds the cloud as a whole still turns one way about the vertical. */
static shz_vec3_t random_axis(uint32_t *state) {
    const shz_sincos_t lean = shz_sincosf(TILT * next_unit(state));
    const shz_sincos_t side = shz_sincosu16((uint16_t)(next_unit(state) * 65536.0f));
    return shz_vec3_init(lean.sin * side.cos, lean.cos, lean.sin * side.sin);
}

/* A speed, in the cloud's turns: from half to twice it. */
static float random_speed(uint32_t *state) { return shz_fmaf(1.5f, next_unit(state), 0.5f); }

/* The orbit about unit AXIS through START, at SPEED, from PHASE (16-bit units), its second radius FLAT times its
 * first, a bob of BOB. */
static void put_orbit(orbit_t *o, shz_vec3_t start, shz_vec3_t axis, float speed, float phase, float flat,
                      float bob) {
    const shz_vec3_t centre = shz_vec3_scale(axis, shz_vec3_dot(start, axis));
    const shz_vec3_t u = shz_vec3_sub(start, centre);
    const shz_vec3_t v = shz_vec3_scale(shz_vec3_cross(axis, u), flat);
    /* The cloud's height: every y STRETCH times. Mirrored left for right (x negated), so its dense band leans up to
     * the left, and the speed negated with it, so it still turns the same way about the vertical. */
    o->cx = -centre.x;
    o->cy = STRETCH * centre.y;
    o->cz = centre.z;
    o->ux = -u.x;
    o->uy = STRETCH * u.y;
    o->uz = u.z;
    o->vx = -v.x;
    o->vy = STRETCH * v.y;
    o->vz = v.z;
    o->speed = -speed * SPIN * (65536.0f / TAU);
    o->phase = phase;
    o->bob = STRETCH * bob;
}

/* The points' orbits, in the order of the points (so a clump or a stream is of mixed colours). Three kinds, drawn
 * for each point:
 *   a clump's (IN_CLUMPS): about one of CLUMPS centres, denser to the middle; a clump turns as one, on its own
 *     axis at its own speed, so it stays a clump;
 *   a stream's (IN_STREAMS): along an arc of one of STREAMS circles, with a little spread; it orbits about the
 *     circle's own axis, so the stream flows along itself;
 *   loose (the rest): anywhere from the centre out (a few, FLUNG, far out), each on an orbit of its own, some
 *     backwards, ellipses, bobbing. */
static void make_orbits(orbit_t *orbits, unsigned points) {
    uint32_t state = SEED;
    struct {
        shz_vec3_t at, axis;
        float size, speed;
    } clumps[CLUMPS];
    struct {
        shz_vec3_t axis, e1, e2;
        float radius, from, length, speed;
    } streams[STREAMS];
    for (unsigned c = 0; c < CLUMPS; ++c) {
        const float out = shz_fmaf(0.8f, next_unit(&state), 0.15f);
        clumps[c].at = shz_vec3_scale(random_direction(&state), RADIUS * out);
        clumps[c].axis = random_axis(&state);
        clumps[c].size = RADIUS * shz_fmaf(0.2f, next_unit(&state), 0.1f);
        clumps[c].speed = random_speed(&state);
    }
    for (unsigned c = 0; c < STREAMS; ++c) {
        const shz_vec3_t axis = random_axis(&state);
        /* Two directions across the axis. */
        const shz_vec3_t across = shz_fabsf(axis.x) < 0.9f ? shz_vec3_init(1.0f, 0.0f, 0.0f)
                                                           : shz_vec3_init(0.0f, 0.0f, 1.0f);
        const shz_vec3_t e1 = shz_vec3_normalize(shz_vec3_cross(axis, across));
        streams[c].axis = axis;
        streams[c].e1 = e1;
        streams[c].e2 = shz_vec3_cross(axis, e1);
        streams[c].radius = RADIUS * shz_fmaf(0.7f, next_unit(&state), 0.45f);
        streams[c].from = TAU * next_unit(&state);
        streams[c].length = shz_fmaf(2.0f, next_unit(&state), 1.2f);
        streams[c].speed = shz_fmaf(1.0f, next_unit(&state), 1.0f);
    }
    for (unsigned index = 0; index < points; ++index) {
        orbit_t *o = &orbits[index];
        const float kind = next_unit(&state);
        if (kind < IN_CLUMPS) {
            const unsigned c = (unsigned)(next_unit(&state) * (float)CLUMPS);
            const float d = next_unit(&state);
            const shz_vec3_t start =
                shz_vec3_add(clumps[c].at, shz_vec3_scale(random_direction(&state), clumps[c].size * d * d));
            put_orbit(o, start, clumps[c].axis, clumps[c].speed, 0.0f, 1.0f, 0.0f);
        } else if (kind < IN_CLUMPS + IN_STREAMS) {
            const unsigned c = (unsigned)(next_unit(&state) * (float)STREAMS);
            const shz_sincos_t along = shz_sincosf(shz_fmaf(streams[c].length, next_unit(&state), streams[c].from));
            const shz_vec3_t on = shz_vec3_add(shz_vec3_scale(streams[c].e1, streams[c].radius * along.cos),
                                               shz_vec3_scale(streams[c].e2, streams[c].radius * along.sin));
            const shz_vec3_t start =
                shz_vec3_add(on, shz_vec3_scale(random_direction(&state), 0.07f * RADIUS * next_unit(&state)));
            put_orbit(o, start, streams[c].axis, streams[c].speed, 0.0f, 1.0f, 0.0f);
        } else {
            /* From the centre out: u^0.75 of RADIUS (fuller inside than an even ball, thinner at its edge), or
             * flung out to FLUNG_OUT. */
            const float u = next_unit(&state);
            const float out = next_unit(&state) < FLUNG / (1.0f - IN_CLUMPS - IN_STREAMS)
                                  ? shz_fmaf(FLUNG_OUT - 1.1f, u, 1.1f)
                                  : shz_sqrtf_fsrra(u * shz_sqrtf_fsrra(u));
            const shz_vec3_t start = shz_vec3_scale(random_direction(&state), RADIUS * out);
            float speed = random_speed(&state);
            if (next_unit(&state) < RETROGRADE)
                speed = -shz_fmaf(0.5f, next_unit(&state), 0.35f);
            const float flat = next_unit(&state) < ELLIPSES ? shz_fmaf(0.4f, next_unit(&state), 0.5f) : 1.0f;
            const float bob = next_unit(&state) < WOBBLES ? 0.15f * RADIUS * out * next_unit(&state) : 0.0f;
            put_orbit(o, start, random_axis(&state), speed, next_unit(&state) * 65536.0f, flat, bob);
        }
    }
}

/* Moves the splash on by DT seconds. Returns whether the logo locked into place in it. */
static bool update(splash_state_t *s, const splash_pad_t *pad, float dt) {
    s->t += dt;
    s->spin += dt * shz_fmaf(3.0f, pad->x, 1.0f); /* the stick turns every orbit faster, or back */
    if (pad->any)
        s->played_at = s->t;
    s->yaw = shz_wrapf(turn(s->yaw, pad->x, 2.6f, dt, 1.0e9f), -3.1415927f, 3.1415927f);
    s->pitch = turn(s->pitch, pad->y, 1.6f, dt, 1.25f);
    if (pad->burst)
        s->burst = 0.45f;
    if (s->burst > 0.0f) {
        s->burst -= dt;
        s->g = shz_fmaxf(0.0f, s->g - 2.4f * dt);
    } else if (s->t > INTRO_S) {
        const float target = 1.0f - pad->trigger;
        s->g = s->g < target ? shz_fminf(target, s->g + dt * (1.0f / GATHER_S)) : shz_fmaxf(target, s->g - 2.0f * dt);
    }
    const bool whole = s->g >= 1.0f, locked = whole && !s->whole;
    if (locked)
        s->whole_at = s->t;
    s->whole = whole;
    if (pad->skip)
        s->skip = true;
    if (s->fade_at < 0.0f && s->ready &&
        (s->skip || s->t >= CAP_S ||
         (s->t >= SHORTEST_S && whole && s->t - s->whole_at >= HOLD_S && s->t - s->played_at >= QUIET_S)))
        s->fade_at = s->t;
    return locked;
}

/* The light of the frame: faded in, and out once the fade has begun. */
static float light_of(const splash_state_t *s) {
    const float fade_in = shz_saturatef(s->t * (1.0f / FADE_IN_S));
    const float fade_out = s->fade_at < 0.0f ? 0.0f : shz_saturatef((s->t - s->fade_at) * (1.0f / FADE_OUT_S));
    return fade_in * (1.0f - fade_out);
}

/* The art as one quad into the open list (QUAD_HEADER's), as Sonic Adventure draws it (384 x 256 at 0.78125 about
 * the screen's centre, U 0..192/256, V 0..255/256, bilinear), at LIGHT over BACKGROUND, ALPHA (the translucent
 * list's). */
static void put_art(const pvr_poly_hdr_t *quad_header, float width, float height, float light, uint32_t background,
                    float alpha) {
    const float scale = SCALE_480 * height * (1.0f / 480.0f);
    const float half_w = 0.5f * (float)SHZ_SPLASH_LOGO_WIDTH * scale;
    const float half_h = 0.5f * (float)SHZ_SPLASH_LOGO_HEIGHT * scale;
    const float x0 = 0.5f * width - half_w, x1 = 0.5f * width + half_w;
    const float y0 = 0.5f * height - half_h, y1 = 0.5f * height + half_h;
    const float u1 = (float)SHZ_SPLASH_LOGO_WIDTH / (float)TEX_W;
    shade_t colour = shade(light, background);
    colour.base = (colour.base & 0x00ffffffu) | (uint32_t)(shz_saturatef(alpha) * 255.0f + 0.5f) << 24;
    pvr_poly_hdr_t *out = pvr_dr_target();
    *out = *quad_header;
    pvr_dr_commit(out);
    put_vertex(false, x0, y0, 1.0f, 0.0f, 0.0f, colour);
    put_vertex(false, x1, y0, 1.0f, u1, 0.0f, colour);
    put_vertex(false, x0, y1, 1.0f, 0.0f, TEX_V_SPAN, colour);
    put_vertex(true, x1, y1, 1.0f, u1, TEX_V_SPAN, colour);
}

/* The frame's points into the open opaque list. Returns how many were drawn; *HEADER_COUNT, how many headers. */
static unsigned draw(const splash_state_t *s, const cloud_t *cloud, const pvr_sprite_hdr_t *header, float width,
                     float height, uint32_t background, unsigned *header_count) {
    const float light = light_of(s);
    /* The view: screen from clip space, perspective, the camera back from the logo, the pad's turn and the
     * cloud's sway; right-multiplied, so the points take them last to first. */
    const shz_sincos_t half_fov = shz_sincosf(0.5f * FOV);
    const float k = 0.5f * height * half_fov.cos * shz_invf_fsrra(half_fov.sin); /* screen pixels at w = 1 */
    const float distance = k * shz_invf_fsrra(SCALE_480 * height * (1.0f / 480.0f));
    const float g_eased = shz_smoothstepf(s->g, 0.0f, 1.0f), loose = 1.0f - g_eased;
    const float camera = distance * shz_fmaf(DOLLY, loose, 1.0f);
    shz_xmtrx_init_screen(width, height);
    shz_xmtrx_perspective(FOV, width * shz_invf_fsrra(height), 1.0f);
    shz_xmtrx_translate(0.0f, 0.0f, -camera);
    shz_xmtrx_rotate_x(s->pitch + 0.12f * loose * shz_sinf(0.45f * s->t));
    shz_xmtrx_rotate_y(s->yaw + 0.45f * loose * shz_sinf(0.6f * s->t));

    const float corner_x = 0.5f * (float)SHZ_SPLASH_LOGO_WIDTH, corner_y = 0.5f * (float)SHZ_SPLASH_LOGO_HEIGHT;
    const float inv_reach = shz_inv_sqrtf_fsrra(corner_x * corner_x + corner_y * corner_y); /* the art's corner */
    const float g1 = s->g * (1.0f + SPREAD);
    const float ripple_t = s->whole ? s->t - s->whole_at : RIPPLE_S;
    const float ripple = ripple_t < RIPPLE_S ? RIPPLE * (1.0f - ripple_t * (1.0f / RIPPLE_S)) : 0.0f;

    /* Colours: every point its block of the art from the start, in the cloud too; faded in from and out to the
     * background. */
    const shade_t near = shade(light, background);
    const shade_t far = shade(light * shz_fmaf(-FAR_DIM, loose, 1.0f), background);

    /* While the points are loose, each batch goes out in two runs, the points nearer than the logo's plane under
     * the colour's own header, the rest under a dimmer one: two headers a batch of 32, 1/32 more TA data. */
    const bool split = loose > 0.0f;

    alignas(32) shz_vec4_t points[BATCH];
    float halves[BATCH];
    uint32_t us[BATCH][2], vs[BATCH][2];
    const uint8_t *xy = cloud->xy;
    unsigned index = 0;
    unsigned drawn = 0, header_total = 0;
    for (unsigned group = 0; group < cloud->cut.groups; ++group) {
        const float block = (float)cloud->cut.size[group], half_block = 0.5f * block * OVERLAP * k;
        const float origin_x = 0.5f * block - corner_x, origin_y = corner_y - 0.5f * block;
        /* A block's texels, widened as its sprite is: V on Sonic Adventure's 255/256 of the texture. */
        const float pad = 0.5f * block * (OVERLAP - 1.0f);
        const float to_u = 1.0f / (float)TEX_W, to_v = TEX_V_SPAN / (float)TEX_H;
        if (!split) {
            put_header(header, near);
            ++header_total;
        }
        for (unsigned left = cloud->cut.count[group]; left;) {
            const unsigned n = left < BATCH ? left : BATCH;
            left -= n;
            /* The batch's positions. */
            for (unsigned j = 0; j < n; ++j, xy += 2, ++index) {
                const float lx = shz_fmaf((float)xy[0], block, origin_x);
                const float ly = shz_fmaf(-(float)xy[1], block, origin_y);
                float x = lx, y = ly, z = 0.0f, size = 1.0f;
                if (!s->whole) {
                    const uint32_t h1 = mix32(index * 0x9e3779b9u + 0x5348345au);
                    const float reach = shz_sqrtf_fsrra(shz_fmaf(lx, lx, shz_fmaf(ly, ly, 1.0f))) * inv_reach;
                    const float delay = shz_fmaf(0.6f, reach, 0.4f * unit16(h1 >> 16));
                    const float e = shz_smoothstepf(shz_fmaf(-SPREAD, delay, g1), 0.0f, 1.0f);
                    if (e < 1.0f) {
                        const uint32_t h3 = mix32(h1 + 0x2545f491u);
                        /* Its orbit: centre + cos a u + sin a v, a bob of sin 2a along the vertical. */
                        const orbit_t *o = &cloud->orbits[index];
                        SHZ_PREFETCH(o + 2); /* the table streams through the cache: the next lines on their way */
                        const shz_sincos_t a =
                            shz_sincosu16((uint16_t)(int32_t)shz_fmaf(o->speed, s->spin, o->phase));
                        const float bob = 2.0f * o->bob * a.sin * a.cos;
                        const float gx = shz_fmaf(a.cos, o->ux, shz_fmaf(a.sin, o->vx, o->cx));
                        const float gy = shz_fmaf(a.cos, o->uy, shz_fmaf(a.sin, o->vy, o->cy + bob));
                        const float gz = shz_fmaf(a.cos, o->uz, shz_fmaf(a.sin, o->vz, o->cz));
                        x = shz_lerpf(gx, lx, e);
                        y = shz_lerpf(gy, ly, e);
                        z = gz * (1.0f - e);
                        if (e > 0.0f) {
                            const float amplitude = TURBULENCE * 4.0f * e * (1.0f - e);
                            const shz_sincos_t p = shz_sincosf(shz_fmaf(TAU, unit16(h3 >> 16), 3.1f * s->t));
                            const shz_sincos_t q = shz_sincosf(shz_fmaf(TAU, unit16(h3 >> 8), 2.3f * s->t));
                            x = shz_fmaf(amplitude, p.sin, x);
                            y = shz_fmaf(amplitude, q.sin, y);
                            z = shz_fmaf(amplitude, p.cos * q.cos, z);
                        }
                        size = shz_fmaf(1.0f - STAR, e, STAR);
                    }
                } else if (ripple > 0.0f) {
                    /* A wave running out from the centre at RIPPLE_SPEED, flat ahead of its front. */
                    const float reach = shz_sqrtf_fsrra(shz_fmaf(lx, lx, shz_fmaf(ly, ly, 1.0f)));
                    const float behind = RIPPLE_SPEED * ripple_t - reach;
                    z = ripple * shz_sinf(-RIPPLE_WAVE * behind) * shz_saturatef(RIPPLE_WAVE * behind);
                }
                points[j] = shz_vec4_init(x, y, z, 1.0f);
                halves[j] = size * half_block;
                const float tx = (float)xy[0] * block, ty = (float)xy[1] * block;
                us[j][0] = uv16((tx - pad) * to_u);
                us[j][1] = uv16((tx + block + pad) * to_u);
                vs[j][0] = uv16((ty - pad) * to_v);
                vs[j][1] = uv16((ty + block + pad) * to_v);
            }
            /* Through XMTRX, the batch at once. */
            unsigned nearer = 0;
            for (unsigned j = 0; j < n; ++j) {
                points[j] = shz_xmtrx_transform_vec4(points[j]);
                nearer += points[j].w <= camera;
            }
            /* To the TA: the near run, then the far one. */
            for (unsigned run = 0; run < (split ? 2u : 1u); ++run) {
                if (split) {
                    if (run == 0 ? !nearer : nearer == n)
                        continue;
                    put_header(header, run == 0 ? near : far);
                    ++header_total;
                }
                for (unsigned j = 0; j < n; ++j) {
                    const shz_vec4_t v = points[j];
                    if (v.w < NEAR_W || (split && (v.w <= camera) != (run == 0)))
                        continue;
                    const float inv_w = shz_invf_fsrra(v.w);
                    const float sx = v.x * inv_w, sy = v.y * inv_w, half = halves[j] * inv_w;
                    put_sprite(sx - half, sy - half, sx + half, sy + half, v.z * inv_w, us[j][0], vs[j][0],
                               us[j][1], vs[j][1]);
                    ++drawn;
                }
            }
        }
    }
    *header_count = header_total;
    return drawn;
}

unsigned shz_splash_points(unsigned step) {
    shz_splash_cut_t cut;
    return shz_splash_cut(step, NULL, &cut);
}

uint32_t shz_splash_vertex_bytes(unsigned step) {
    return shz_splash_points(step) * VERTEX_BYTES_A_POINT;
}

unsigned shz_splash_step_for(uint32_t vertex_buffer_bytes) {
    for (unsigned step = 2; step <= 4; ++step)
        if (shz_splash_vertex_bytes(step) <= vertex_buffer_bytes)
            return step;
    return 0;
}

static void set_background(uint32_t rgb) {
    pvr_set_bg_color((float)(rgb >> 16 & 0xffu) * (1.0f / 255.0f), (float)(rgb >> 8 & 0xffu) * (1.0f / 255.0f),
                     (float)(rgb & 0xffu) * (1.0f / 255.0f));
}

/* Starts the splash's own PVR if the program has not started one: the opaque and translucent lists, the vertex
 * buffer for STEP, in the program's video mode. Returns whether it did; *RESULT, SHZ_SPLASH_BAD_PVR if the running
 * one cannot take the splash. */
static bool own_pvr(unsigned step, uint32_t background, int *result) {
    pvr_stats_t stats;
    *result = SHZ_SPLASH_OK;
    if (pvr_get_stats(&stats) == 0) {
        const uint32_t lists = 1u << PVR_LIST_OP_POLY | 1u << PVR_LIST_TR_POLY;
        if ((stats.enabled_list_mask & lists) != lists || pvr_vertex_dma_enabled())
            *result = SHZ_SPLASH_BAD_PVR;
        return false;
    }
    const uint32_t bytes = shz_splash_vertex_bytes(step);
    pvr_init_params_t params = {
        .opb_sizes = { PVR_BINSIZE_16, PVR_BINSIZE_0, PVR_BINSIZE_16, PVR_BINSIZE_0, PVR_BINSIZE_0 },
        .vertex_buf_size = (int)((bytes + 0xffffu) & ~0xffffu),
        .opb_overflow_count = 3,
    };
    vid_clear(background >> 16 & 0xffu, background >> 8 & 0xffu, background & 0xffu);
    pvr_init(&params);
    return true;
}

static void sum_into(shz_splash_frames_t *out, const splash_sums_t *in) {
    out->frames = in->frames;
    out->late = in->late;
    out->late_by_work = in->late_work;
    out->gap_max_us = (uint32_t)in->gap_max;
    out->work_mean_us = in->frames ? (uint32_t)(in->work_us / in->frames) : 0;
    out->work_max_us = (uint32_t)in->work_max;
    out->wait_mean_us = in->frames ? (uint32_t)(in->wait_us / in->frames) : 0;
    out->loose_frames = in->loose_frames;
    out->loose_work_mean_us = in->loose_frames ? (uint32_t)(in->loose_work_us / in->loose_frames) : 0;
    out->loose_work_max_us = (uint32_t)in->loose_work_max;
    out->points_max = in->points_max;
    out->ta_bytes_max = in->ta_bytes_max;
    out->vertex_buffer_max = (uint32_t)in->ta_max;
    out->render_max_us = (uint32_t)(in->render_max_ns / 1000u);
}

int shz_splash_run(const shz_splash_options_t *options) {
    static const shz_splash_options_t defaults = SHZ_SPLASH_DEFAULTS;
    if (!options)
        options = &defaults;
    const unsigned step = options->step ? options->step : SHZ_SPLASH_STEP_DEFAULT;
    const shz_splash_sound_t *sound = options->sound;
    const uint32_t from = options->background_from & 0xffffffu, to = options->background_to & 0xffffffu;

    cloud_t cloud;
    cloud.points = shz_splash_cut(step, NULL, &cloud.cut);
    if (!cloud.points)
        return SHZ_SPLASH_BAD_STEP;
    int result;
    const bool own = own_pvr(step, from, &result);
    if (result != SHZ_SPLASH_OK)
        return result;
    const uint64_t setup_begin = timer_us_gettime64();

    /* The orbits and the blocks, one allocation, freed after the last frame. */
    const size_t orbit_bytes = sizeof(orbit_t) * cloud.points;
    uint8_t *table = memalign(32, orbit_bytes + 2u * cloud.points);
    /* The art's texture, in VRAM for the splash's length (as Sonic Adventure's: 512 x 256 RGB565, 256 KiB). */
    const pvr_ptr_t tex = table ? pvr_mem_malloc(TEX_W * TEX_H * 2u) : NULL;
    result = !table ? SHZ_SPLASH_NO_MEMORY : !tex ? SHZ_SPLASH_NO_VRAM : load_art(tex);
    if (result != SHZ_SPLASH_OK) {
        if (tex)
            pvr_mem_free(tex);
        free(table);
        if (own)
            pvr_shutdown();
        return result;
    }
    cloud.orbits = (orbit_t *)table;
    cloud.xy = table + orbit_bytes;
    (void)shz_splash_cut(step, table + orbit_bytes, &cloud.cut);
    make_orbits(cloud.orbits, cloud.points);

    const unsigned format = PVR_TXRFMT_RGB565 | PVR_TXRFMT_NONTWIDDLED;
    /* The points' sprite header, its colours set each frame: opaque, textured (modulated by the base colour, plus
     * the offset colour: the fades), bilinear, clamped (a block at the art's edge does not wrap), depth tested. */
    pvr_sprite_cxt_t context;
    pvr_sprite_cxt_txr(&context, PVR_LIST_OP_POLY, format, TEX_W, TEX_H, tex, PVR_FILTER_BILINEAR);
    context.gen.culling = PVR_CULLING_NONE;
    context.gen.specular = PVR_SPECULAR_ENABLE;
    context.depth.comparison = PVR_DEPTHCMP_GEQUAL;
    context.depth.write = PVR_DEPTHWRITE_ENABLE;
    context.txr.uv_clamp = PVR_UVCLAMP_UV;
    alignas(32) pvr_sprite_hdr_t header;
    pvr_sprite_compile(&header, &context);
    /* The held logo's polygon header: the same texture as one quad, as Sonic Adventure draws it (bilinear, no
     * clamp), the fades by its vertices' colours. */
    alignas(32) pvr_poly_hdr_t quad_header[2]; /* opaque (held), translucent (the crossfade over the points) */
    for (unsigned i = 0; i < 2; ++i) {
        pvr_poly_cxt_t quad_context;
        pvr_poly_cxt_txr(&quad_context, i ? PVR_LIST_TR_POLY : PVR_LIST_OP_POLY, format, TEX_W, TEX_H, tex,
                         PVR_FILTER_BILINEAR);
        quad_context.gen.culling = PVR_CULLING_NONE;
        quad_context.gen.specular = PVR_SPECULAR_ENABLE;
        quad_context.depth.comparison = PVR_DEPTHCMP_ALWAYS;
        quad_context.depth.write = i ? PVR_DEPTHWRITE_DISABLE : PVR_DEPTHWRITE_ENABLE;
        pvr_poly_compile(&quad_header[i], &quad_context);
    }

    const float width = (float)vid_mode->width, height = (float)vid_mode->height;
    alignas(32) splash_state_t s;
    alignas(32) splash_sums_t sums[2];
    shz_memset(&s, 0, sizeof(s));
    shz_memset(sums, 0, sizeof(sums));
    s.fade_at = -1.0f;
    s.played_at = -QUIET_S;
    uint32_t held = 0;
    (void)read_pad(&held, options->interactive, options->skippable); /* a button already down does not count */

    int sound_result = 0;
    bool sounding = false;
    if (sound && sound->load) {
        sound_result = sound->load(sound->user);
        sounding = sound_result == 0;
    } else {
        sounding = sound != NULL;
    }
    const uint64_t setup_us = timer_us_gettime64() - setup_begin;

    const uint64_t begin = timer_us_gettime64();
    uint64_t last = begin, last_ready = 0, last_work = 0;
    bool first = true, loaded = false;
    unsigned held_frames = 0, frame_index = 0;
    float rest_at = -1.0f;
    for (;;) {
        /* The frame's one wait: a program may do its loading there. */
        const uint64_t wait_begin = timer_us_gettime64();
        pvr_wait_ready();
        const uint64_t now = timer_us_gettime64();
        if (!first) {
            /* The last frame's: late when its scene came more than one and a half frames after the one before (a
             * vertical blank missed); by its work when that took more than a frame. */
            splash_sums_t *st = &sums[loaded];
            const uint64_t gap = now - last_ready;
            if (gap > st->gap_max)
                st->gap_max = gap;
            if (gap > 25000u) {
                ++st->late;
                st->late_work += last_work > 16667u;
            }
            st->wait_us += now - wait_begin;
            pvr_stats_t pvr;
            if (pvr_get_stats(&pvr) == 0) {
                if (pvr.vtx_buffer_used > st->ta_max)
                    st->ta_max = pvr.vtx_buffer_used;
                /* The first renders after pvr_init() can read a time of seconds: from the third frame on. */
                if (frame_index >= 3 && pvr.rnd_last_time > st->render_max_ns)
                    st->render_max_ns = pvr.rnd_last_time;
            }
        }
        last_ready = now;
        ++frame_index;
        const float dt = shz_fminf((float)(now - last) * 1.0e-6f, 0.05f);
        last = now;

        const splash_pad_t pad = read_pad(&held, options->interactive, options->skippable);
        s.ready = !options->ready || options->ready(options->user);
        loaded = s.ready;
        const bool locked = update(&s, &pad, first ? 0.0f : dt);
        if (first && sounding && sound->start)
            sounding = sound->start(sound->user) == 0;
        first = false;
        const float fade_out = s.fade_at < 0.0f ? 0.0f : (s.t - s.fade_at) * (1.0f / FADE_OUT_S);
        if (fade_out >= 1.0f)
            break;
        if (sounding) {
            if (locked && sound->lock)
                sound->lock(sound->user);
            if (s.fade_at >= 0.0f && sound->gain)
                sound->gain(sound->user, (uint8_t)(255.0f * (1.0f - fade_out) + 0.5f));
        }

        /* The background: from the screen before to black (Sonic Adventure's) as it fades in, from black to the
         * screen after as it fades out. */
        const uint32_t background = s.fade_at < 0.0f
                                        ? rgb_lerp(from, BACKGROUND, shz_saturatef(s.t * (1.0f / FADE_IN_S)))
                                        : rgb_lerp(BACKGROUND, to, shz_saturatef(fade_out));
        set_background(background);
        pvr_scene_begin();
        pvr_list_begin(PVR_LIST_OP_POLY);
        unsigned header_count;
        const bool loose_frame = !s.whole;
        /* At rest (whole, the ripple run, the view's turn sprung back): the art as one quad, crossfaded in over the
         * landed points, then alone. */
        const bool rest = s.whole && s.t - s.whole_at >= RIPPLE_S && shz_fabsf(s.yaw) < 1.0e-4f &&
                          shz_fabsf(s.pitch) < 1.0e-4f;
        if (!rest)
            rest_at = -1.0f;
        else if (rest_at < 0.0f)
            rest_at = s.t;
        const float swap = rest ? shz_saturatef((s.t - rest_at) * (1.0f / CROSSFADE_S)) : 0.0f;
        held_frames += swap >= 1.0f;
        unsigned drawn = 0;
        if (swap >= 1.0f) {
            put_art(&quad_header[0], width, height, light_of(&s), background, 1.0f);
            header_count = 1;
        } else {
            drawn = draw(&s, &cloud, &header, width, height, background, &header_count);
            if (swap > 0.0f) {
                pvr_list_finish();
                pvr_list_begin(PVR_LIST_TR_POLY);
                put_art(&quad_header[1], width, height, light_of(&s), background, swap);
                ++header_count;
            }
        }
        pvr_list_finish();
        pvr_scene_finish();
        splash_sums_t *st = &sums[loaded];
        last_work = timer_us_gettime64() - now;
        st->work_us += last_work;
        if (last_work > st->work_max)
            st->work_max = last_work;
        if (loose_frame) {
            ++st->loose_frames;
            st->loose_work_us += last_work;
            if (last_work > st->loose_work_max)
                st->loose_work_max = last_work;
        }
        if (drawn > st->points_max)
            st->points_max = drawn;
        if (32u * header_count + 64u * drawn > st->ta_bytes_max)
            st->ta_bytes_max = 32u * header_count + 64u * drawn;
        ++st->frames;
    }
    const uint64_t length = timer_us_gettime64() - begin;
    if (sound && sound_result == 0 && sound->unload)
        sound->unload(sound->user);
    set_background(to);
    if (own) {
        /* The last scene was the splash's: wait for it, then leave the screen on the colour after. */
        pvr_wait_ready();
        pvr_mem_free(tex);
        pvr_shutdown();
        vid_clear(to >> 16 & 0xffu, to >> 8 & 0xffu, to & 0xffu);
    } else {
        pvr_mem_free(tex);
    }
    free(table);

    if (options->stats) {
        shz_splash_stats_t *out = options->stats;
        shz_memset(out, 0, sizeof(*out));
        out->length_us = (uint32_t)length;
        out->setup_us = (uint32_t)setup_us;
        out->step = step;
        out->points = cloud.points;
        out->held_frames = held_frames;
        out->sound = sound_result;
        out->skipped = s.skip;
        sum_into(&out->loading, &sums[0]);
        sum_into(&out->loaded, &sums[1]);
    }
    return SHZ_SPLASH_OK;
}
