#include <errno.h>
#include <stdint.h>

#define IE_TARGET_IE64 1
#include <intuitionengine.h>

#include <sh4zam/shz_complex.h>
#include <sh4zam/shz_matrix.h>
#include <sh4zam/shz_xmtrx.h>
#include <sh4zam/shz_quat.h>

#ifndef BENCH_ITERATIONS
#define BENCH_ITERATIONS 1024
#endif
static_assert(BENCH_ITERATIONS > 0 && BENCH_ITERATIONS <= UINT32_MAX);

enum { VERTICES = 64, ANGLES = 256, FFT_SIZE = 128 };

static const volatile shz_mat4x4_t model = { .elem = {
    1.0f, 0.25f, 0.0f, 0.0f,
    0.0f, 0.75f, 0.5f, 0.0f,
    0.125f, 0.0f, 1.25f, 0.0f,
    2.0f, -1.0f, 0.5f, 1.0f,
} };
static const volatile shz_mat4x4_t view = { .elem = {
    0.0f, 1.0f, 0.0f, 0.0f,
    -1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.5f, 0.0f, -2.0f, 1.0f,
} };
static const volatile shz_quat_t rotation = { .w = 0.8f, .x = 0.36f, .y = 0.48f };
static volatile shz_vec4_t vertices[VERTICES];
static volatile float angles[ANGLES];
static volatile shz_complex_t samples[FFT_SIZE];
static volatile uint32_t checksum;

// The IEScript reads these 32-bit words using the symbol in the linker map.
volatile uint32_t bench_report[6];

static float sample(uint32_t *state)
{
    *state = *state * 1664525u + 1013904223u;
    return ((int)(*state >> 24) - 127) * (1.0f / 32.0f);
}

static void initialise_inputs(void)
{
    uint32_t state = 1;
    for (unsigned i = 0; i < VERTICES; ++i) {
        vertices[i].x = sample(&state);
        vertices[i].y = sample(&state);
        vertices[i].z = sample(&state) + 5.0f;
        vertices[i].w = 1.0f;
    }
    for (unsigned i = 0; i < ANGLES; ++i)
        angles[i] = sample(&state) + (float)i * 0.375f - 48.0f;
    for (unsigned i = 0; i < FFT_SIZE; ++i) {
        samples[i].real = sample(&state);
        samples[i].imag = sample(&state);
    }
}

static uint32_t mix(uint32_t hash, float result)
{
    const union { float value; uint32_t bits; } word = { .value = result };
    return (hash ^ word.bits) * 16777619u;
}

static uint32_t mix_vec4(uint32_t hash, shz_vec4_t result)
{
    for (unsigned i = 0; i < 4; ++i)
        hash = mix(hash, result.e[i]);
    return hash;
}

static uint32_t mix_vec3(uint32_t hash, shz_vec3_t result)
{
    for (unsigned i = 0; i < 3; ++i)
        hash = mix(hash, result.e[i]);
    return hash;
}

#ifdef BENCH_MULT
// The matrix multiply workload: shz_mat4x4_mult and shz_mat4x4_apply alone.
static uint32_t mult_phase(bool in_place)
{
    uint32_t hash = 2166136261u;
    shz_mat4x4_t lhs = model;
    const shz_mat4x4_t rhs = view;

    for (unsigned i = 0; i < 32; ++i) {
        shz_mat4x4_t out;
        lhs.col[3].x = (float)i * 0.125f;
        if (in_place) {
            out = lhs;
            shz_mat4x4_apply(&out, &rhs);
        } else {
            shz_mat4x4_mult(&out, &lhs, &rhs);
        }
        for (unsigned j = 0; j < 16; ++j)
            hash = mix(hash, out.elem[j]);
    }
    return hash;
}

static void maths_phase(void)
{
    checksum = mult_phase(false) * 16777619u ^ mult_phase(true);
}
#else
static void maths_phase(void)
{
    uint32_t hash = 2166136261u;
    const shz_mat4x4_t m = model;
    const shz_mat4x4_t v = view;
    const shz_quat_t q = rotation;
    const shz_vec3_t axis = shz_vec3_init(0.25f, -0.5f, 0.75f);
    shz_complex_t spectrum[FFT_SIZE];

    for (unsigned i = 0; i < VERTICES; ++i) {
        const shz_vec4_t transformed = shz_mat4x4_transform_vec4(&m, vertices[i]);
        hash = mix_vec4(hash, transformed);
        hash = mix(hash, shz_vec4_dot(transformed, vertices[i]));
    }

    shz_xmtrx_load_4x4(&m);
    shz_xmtrx_apply_4x4(&v);
    for (unsigned i = 0; i < VERTICES; ++i)
        hash = mix_vec4(hash, shz_xmtrx_transform_vec4(vertices[i]));

    for (unsigned i = 0; i < VERTICES; ++i) {
        const shz_vec3_t input = shz_vec3_init(vertices[i].x, vertices[i].y, vertices[i].z);
        const shz_vec3_t unit = shz_vec3_normalize(input);
        hash = mix_vec3(hash, unit);
        hash = mix(hash, shz_vec3_dot(unit, axis));
        hash = mix_vec3(hash, shz_vec3_cross(unit, axis));
        hash = mix_vec3(hash, shz_quat_transform_vec3(q, unit));
    }

    for (unsigned i = 0; i < ANGLES; ++i) {
        const float angle = angles[i];
        const shz_sincos_t pair = shz_sincosf(angle);
        hash = mix(hash, shz_sinf(angle));
        hash = mix(hash, shz_cosf(angle));
        hash = mix(hash, pair.sin);
        hash = mix(hash, pair.cos);
        const float positive = angle * angle + 0.125f;
        hash = mix(hash, shz_sqrtf(positive));
        hash = mix(hash, shz_inv_sqrtf(positive));
    }

    for (unsigned i = 0; i < FFT_SIZE; ++i)
        spectrum[i] = samples[i];
    shz_fft(spectrum, FFT_SIZE);
    for (unsigned i = 0; i < FFT_SIZE; ++i) {
        hash = mix(hash, spectrum[i].real);
        hash = mix(hash, spectrum[i].imag);
    }
    checksum = hash;
}
#endif

enum { CLOCK_HOOK = 1, CLOCK_RTC = 2 };

static uint32_t read_clock(uint64_t *ticks)
{
    const int error = __ie64_monotonic_ticks(ticks);
    if (error == 0)
        return CLOCK_HOOK;
    if (error != ENOSYS)
        return 0;

    // Picolibc's default hook is a weak ENOSYS stub. Read the engine's
    // microsecond counter, retrying if the low word rolls over.
    const volatile uint32_t *const hi = (const volatile uint32_t *)(uintptr_t)IE_SYSTEM_RTC_MONO_USEC_HI;
    const volatile uint32_t *const lo = (const volatile uint32_t *)(uintptr_t)IE_SYSTEM_RTC_MONO_USEC_LO;
    uint32_t upper, lower;
    do {
        upper = *hi;
        lower = *lo;
    } while (upper != *hi);
    *ticks = ((uint64_t)upper << 32) | lower;
    return CLOCK_RTC;
}

int main(void)
{
    initialise_inputs();
    maths_phase();
    bench_report[2] = checksum;

    uint64_t start, end;
    const uint32_t clock = read_clock(&start);
#ifndef BENCH_CONTROL
    for (uint32_t i = 0; i < BENCH_ITERATIONS; ++i)
        maths_phase();
#endif
    const uint32_t end_clock = read_clock(&end);

    uint32_t status = 74;
    if (clock && clock == end_clock && end >= start && (clock != CLOCK_RTC || end != 0)) {
        const uint64_t elapsed = end - start;
        bench_report[0] = (uint32_t)elapsed;
        bench_report[1] = (uint32_t)(elapsed >> 32);
        bench_report[3] = checksum;
        bench_report[4] = BENCH_ITERATIONS;
        bench_report[5] = clock;
        status = 73;
    }

    if (*(const volatile uint32_t *)(uintptr_t)IE_SYSINFO_FEATURES & IE_SYSINFO_FEATURE_EXIT)
        *(volatile uint32_t *)(uintptr_t)IE_SYSINFO_EXIT = status;
    __builtin_ie64_halt();
}
