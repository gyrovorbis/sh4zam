#ifndef SHZ_TEST_HPP
#define SHZ_TEST_HPP

#include "shz_test_scenario.h"

#include <type_traits>
#include <concepts>
#include <print>
#include <chrono>
#include <algorithm>
#include <array>
#include <tuple>
#include <functional>
#include <bit>
#include <cmath>
#include <cstdint>
#include <sh4zam/shz_sh4zam.hpp>
#include <cglm/cglm.h>

#include <gimbal/algorithms/gimbal_random.h>

#ifndef SHZ_DISABLE_BENCHMARKS
#   define BENCHMARK_ITERATION_COUNT   10
#else
#   define BENCHMARK_ITERATION_COUNT    1
#endif

#define BENCHMARK_ITERATION_MATCHES     3
#define BENCHMARK_CMP_ROUNDS            4

#ifndef BENCHMARK_LINE_PHASE
#   define BENCHMARK_LINE_PHASE         0
#endif

#define BENCHMARK_STR__(x) #x
#define BENCHMARK_STR_(x)  BENCHMARK_STR__(x)

#ifndef BENCHMARK_PC2_UNCACHED_MODE
#   define BENCHMARK_PC2_UNCACHED_MODE  PMCR_PIPELINE_FREEZE_BY_DCACHE_MISS_MODE
#endif

#if SHZ_TARGET == SHZ_SH4
#   define PERF_CNTR       PRFC1
#   define PERF_CNTR2      PRFC0

#   include <kos.h>
#   define PMCR_PMENABLE   0x8000  /* Enable */
#   define PMCR_PMST       0x4000  /* Start */
#   define PMCR_RUN        0xc000  /* Run: Enable | Start */
#   define PMCR_CLR        0x2000  /* Clear */
#   define PMCR_PMCLK      0x0100  /* Clock Type */
#   define PMCR_PMMODE     0x003f  /* Event Mode */

/* PMCR count type field position */
#   define PMCR_PMCLK_SHIFT 8

/* 5ns per count in 1 cycle = 1 count mode(PMCR_COUNT_CPU_CYCLES) */
#   define NS_PER_CYCLE      5

#   define PMCR_CTRL(o)  ( *(reinterpret_cast<volatile uint16_t *>(0xff000084) + (o << 1)) )
#   define PMCTR_HIGH(o) ( *(reinterpret_cast<volatile uint32_t *>(0xff100004) + (o << 1)) )
#   define PMCTR_LOW(o)  ( *(reinterpret_cast<volatile uint32_t *>(0xff100008) + (o << 1)) )

SHZ_FORCE_INLINE uint64_t PERF_CNTR_READ(unsigned o) {
    return ((static_cast<uint64_t>(PMCTR_HIGH(o) & 0xfff) << 32) |
            PMCTR_LOW(o));
}

/* PRFC0: dual-purpose second counter.
   NOTE: this steals PRFC0 away from KOS's perf_cntr_timer_ns() for the
   duration -- harmless here since ns_gettime64() below goes through
   chrono -> newlib gettimeofday -> TMU, never through the perf counters.

   On the UNCACHED pass, caches are deliberately cold every iteration, so
   dcache-miss pipeline-freeze cycles are meaningful there. On the CACHED
   pass, caches are already known to be hot -- dcache misses would just
   read ~0 -- so instead we measure PARALLEL_INSTRUCTION_ISSUED_MODE there,
   which gives a direct hardware count of dual-issued instructions, rather
   than inferring it indirectly from disassembly and address arithmetic. */
#endif

namespace {
    inline uint64_t ns_gettime64(void) noexcept {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::high_resolution_clock::now().time_since_epoch()
        ).count();
    }

    SHZ_NO_INLINE bool isinff(auto&&... values){
        return (std::isinf(values) && ...);
    }

    constexpr std::array<float, 13> unit_domain = {
        -1.0f, -0.99999994f, -0.9f, -0.75f, -0.5f, -0.25f, 0.0f,
         0.25f, 0.5f, 0.75f, 0.9f, 0.99999994f, 1.0f
    };
}

/* Routes a value through volatile storage so that it is opaque to the
   optimizer: defeats __builtin_constant_p() and constant folding, forcing
   a call to exercise its real runtime path rather than GCC's folder. */
template<typename T>
SHZ_FORCE_INLINE T volatile_cast(T value) noexcept {
    volatile T volatile_ = value;
    return volatile_;
}

/* Evaluates fn() at 4097 points spanning [lo, hi], spaced linearly or
   geometrically, and returns the largest error against the double-precision
   reference ref(). Relative error falls back to absolute error wherever
   ref() returns 0. */
template<typename F, typename R>
SHZ_NO_INLINE double max_error(F&& fn, R&& ref, float lo, float hi, bool relative, bool geometric) {
    constexpr int steps = 4096;
    double        worst = 0.0;

    for(int i = 0; i <= steps; ++i) {
        const double s = static_cast<double>(i) / steps;
        const float  x = geometric? static_cast<float>(lo * std::pow(static_cast<double>(hi) / lo, s))
                                  : static_cast<float>(lo + (hi - lo) * s);
        const double r = ref(static_cast<double>(x));
        const double e = std::fabs(static_cast<double>(fn(volatile_cast(x))) - r);

        worst = std::max(worst, (relative && r != 0.0)? e / std::fabs(r) : e);
    }

    return worst;
}

//! Largest relative error of fn() against ref() over [lo, hi]; see max_error().
template<typename F, typename R>
double max_rel_error(F&& fn, R&& ref, float lo, float hi, bool geometric = false) {
    return max_error(std::forward<F>(fn), std::forward<R>(ref), lo, hi, true, geometric);
}

//! Largest absolute error of fn() against ref() over [lo, hi]; see max_error().
template<typename F, typename R>
double max_abs_error(F&& fn, R&& ref, float lo, float hi, bool geometric = false) {
    return max_error(std::forward<F>(fn), std::forward<R>(ref), lo, hi, false, geometric);
}

struct benchmark_stats {
    uint64_t cycles;
    uint64_t last;
    uint64_t avg;
    uint64_t ns;
    uint64_t pc2_last;
    uint64_t pc2_avg;
    unsigned iterations;
    bool     converged;
};

#if defined(__GNUC__) && !defined(__clang__)
#   define BENCHMARK_NO_ICF __attribute__((no_icf))
#else
#   define BENCHMARK_NO_ICF
#endif

template<typename P>
struct benchmark_result_of {
    using type = std::remove_cvref_t<decltype(*std::declval<P>())>;
};

template<>
struct benchmark_result_of<std::nullptr_t> {
    using type = void;
};

template<typename R>
struct benchmark_result_slot {
    R value;
};

template<>
struct benchmark_result_slot<void> {};

template<typename T>
using benchmark_arg_t = std::conditional_t<std::is_copy_constructible_v<std::decay_t<T>>,
                                           std::decay_t<T>,
                                           std::reference_wrapper<std::remove_reference_t<T>>>;

template<typename T>
SHZ_FORCE_INLINE T& benchmark_unwrap(T& arg) noexcept {
    return arg;
}

template<typename T>
SHZ_FORCE_INLINE T& benchmark_unwrap(std::reference_wrapper<T>& arg) noexcept {
    return arg.get();
}

template<typename R, typename... Ts>
struct alignas(32) benchmark_frame {
    std::tuple<Ts...>                              args;
    [[no_unique_address]] benchmark_result_slot<R> result;
};

template<bool CacheFlush, unsigned Copy = 0, typename... Args>
SHZ_NO_INLINE BENCHMARK_NO_ICF SHZ_FUNC_ALIGNAS(32) SHZ_NO_UNROLL_LOOPS
benchmark_stats benchmark_measure(auto res, auto&& function, Args&&... args) noexcept {
    using result_t = typename benchmark_result_of<decltype(res)>::type;

    benchmark_frame<result_t, benchmark_arg_t<Args>...> frame { std::tuple<benchmark_arg_t<Args>...>(std::forward<Args>(args)...), {} };

    uint64_t tmu_sum    = 0;
    uint64_t flush_sum  = 0;
    uint64_t sum        = 0;
    uint64_t prev       = 0;
    int      iterations = -1;
    bool     converged  = false;
#if SHZ_TARGET == SHZ_SH4
    uint64_t pc2_sum    = 0;
    uint64_t pc2_prev   = 0;
    unsigned matches    = 0;
#endif

#if SHZ_TARGET == SHZ_SH4
    SHZ_INSTR_BARRIER();
    auto state = irq_disable();
#endif
    SHZ_INSTR_BARRIER();
    /* On SH4, PMCR already gives us a real per-iteration cycle count, so
       the TMU read (a genuine function call down to hardware registers)
       is just supplementary "ns" reporting -- no reason to pay its call
       overhead (and register pressure) twice per iteration. Hoisted out
       uniformly across backends: other backends don't have a perf-counter
       equivalent yet, but will, and should follow the same shape when
       they do. */
    uint64_t tmu_start = ns_gettime64();
    SHZ_INSTR_BARRIER();

    for(; iterations < BENCHMARK_ITERATION_COUNT; ++iterations) {
        SHZ_INSTR_BARRIER();

#if !defined(SHZ_DISABLE_BENCHMARKS) && (SHZ_TARGET == SHZ_SH4)
        if constexpr(CacheFlush) {
            flush_sum += [] SHZ_NO_INLINE {
                SHZ_INSTR_BARRIER();
                uint64_t flush_start = ns_gettime64();
                SHZ_INSTR_BARRIER();
#   if KOS_VERSION_BELOW(2, 3, 0)
                icache_flush_range(reinterpret_cast<uintptr_t>(&_executable_start),
                                   8 * 1024);
#   else
                icache_inval_range(reinterpret_cast<uintptr_t>(&_executable_start),
                                   ARCH_CACHE_L1_ICACHE_SIZE);
#   endif
                dcache_purge_all();
                return ns_gettime64() - flush_start;
            }();
            SHZ_INSTR_BARRIER();
        }
#endif

        SHZ_INSTR_BARRIER();

#if SHZ_TARGET == SHZ_SH4
        volatile uint16_t* pmcr1  = &PMCR_CTRL(PERF_CNTR);
        volatile uint16_t* pmcr2  = &PMCR_CTRL(PERF_CNTR2);
        uint16_t           start1 = PMCR_CLR | PMCR_RUN
                                  | (PMCR_COUNT_CPU_CYCLES << PMCR_PMCLK_SHIFT)
                                  | PMCR_ELAPSED_TIME_MODE;
        uint16_t           start2 = PMCR_CLR | PMCR_RUN
                                  | (PMCR_COUNT_CPU_CYCLES << PMCR_PMCLK_SHIFT)
                                  | (CacheFlush? BENCHMARK_PC2_UNCACHED_MODE
                                               : PMCR_PARALLEL_INSTRUCTION_ISSUED_MODE);
        uint16_t           stop1  = start1 & ~(PMCR_CLR | PMCR_RUN);
        uint16_t           stop2  = start2 & ~(PMCR_CLR | PMCR_RUN);

        /* Caching perf counter constants and addresses so that they don't need to be
           fetched from the dcache within the harness, polluting our readings. */
        asm volatile("" : "+r"(pmcr1), "+r"(pmcr2), "+r"(start1), "+r"(start2), "+r"(stop1), "+r"(stop2));
        asm volatile("" : "+m"(sum), "+m"(prev), "+m"(pc2_sum), "+m"(pc2_prev), "+m"(flush_sum),
                          "+m"(tmu_start), "+m"(iterations), "+m"(matches), "+m"(state));
        // Align the functin-under-test to an icache line boundary on SH4 for fairness.
        asm volatile(R"(
            .balign 32;;;;;;;;;;;;;;;
            .rept   ()" BENCHMARK_STR_(BENCHMARK_LINE_PHASE) R"( / 2)
            nop
            .endr;;;;;;;;;;;;
            mov.w   %[s1], @%[p1]
            mov.w   %[s2], @%[p2]
        )"
        :
        : [p1] "r"(pmcr1), [p2] "r"(pmcr2), [s1] "r"(start1), [s2] "r"(start2)
        : "memory");
#endif

#ifndef SHZ_MSVC
        asm volatile("" : "+m"(frame.args));
#endif

        if constexpr(std::is_void_v<result_t>) {
            std::apply([&](auto&... a) { function(benchmark_unwrap(a)...); }, frame.args);
        } else {
            frame.result.value = std::apply([&](auto&... a) { return function(benchmark_unwrap(a)...); }, frame.args);
#ifndef SHZ_MSVC
            asm volatile("" : : "m"(frame.result.value));
#endif
        }

        SHZ_INSTR_BARRIER();
#if SHZ_TARGET == SHZ_SH4

        asm volatile(R"(
            mov.w   %[s1], @%[p1]
            mov.w   %[s2], @%[p2]
        )"
        :
        : [p1] "r"(pmcr1), [p2] "r"(pmcr2), [s1] "r"(stop1), [s2] "r"(stop2)
        : "memory");

        uint64_t perfctr_cnt = PERF_CNTR_READ(PERF_CNTR);
        uint64_t pc2_cnt     = PERF_CNTR_READ(PERF_CNTR2);
#endif
        SHZ_INSTR_BARRIER();

        // If we're warming up the cache for the first iteration, don't add metrics.
        if(iterations == -1)
            continue;

#if SHZ_TARGET == SHZ_SH4
        const auto& cnt = perfctr_cnt;
        pc2_sum  += pc2_cnt;
        pc2_prev  = pc2_cnt;
#else
        /* TODO: swap in a real perf-counter read once this backend has one. */
        uint64_t cnt = 0;
#endif
        sum += cnt;
#if SHZ_TARGET == SHZ_SH4
        if(cnt == prev) {
            if(++matches == BENCHMARK_ITERATION_MATCHES) {
                // Have to increment ourselves upon early exit.
                ++iterations;
                converged = true;
                break;
            }
        } else {
            prev = cnt;
            matches = 0;
        }
#endif
        SHZ_INSTR_BARRIER();
    }

    if constexpr(!std::is_void_v<result_t>) {
        if constexpr(std::is_class_v<result_t>)
            [[maybe_unused]] auto tmp = *res = frame.result.value;
        else
            *res = frame.result.value;
    }

    SHZ_INSTR_BARRIER();
    uint64_t tmu_stop = ns_gettime64();
    tmu_sum          = (tmu_stop - tmu_start) - flush_sum;
#if SHZ_TARGET == SHZ_SH4
    SHZ_INSTR_BARRIER();
    irq_restore(state);
#endif
    SHZ_INSTR_BARRIER();

    benchmark_stats stats;
    stats.last       = prev;
    stats.avg        = iterations? (sum / iterations) : 0;
    stats.ns         = iterations? (tmu_sum / iterations) : 0;
#if SHZ_TARGET == SHZ_SH4
    stats.pc2_last   = pc2_prev;
    stats.pc2_avg    = iterations? (pc2_sum / iterations) : 0;
#else
    stats.pc2_last   = 0;
    stats.pc2_avg    = 0;
#endif
    stats.iterations = iterations;
    stats.converged  = converged;
    stats.cycles     = converged? prev : stats.avg;
    return stats;
}

inline void benchmark_print(const char* name, bool cacheFlush, const benchmark_stats& s) noexcept {
#ifndef SHZ_DISABLE_BENCHMARKS
#   if SHZ_TARGET == SHZ_SH4
    std::println("\t{:>30} [{:>8}] : {:6}/{:6} cc, {:6} ns, {:3}/{:3} {}, {:2} calls",
          name,
          cacheFlush? "UNCACHED" : "CACHED",
          s.last,
          s.avg,
          s.ns,
          s.pc2_last,
          s.pc2_avg,
          cacheFlush? "dcf" : "iss",
          s.iterations);
#   else
    std::println("\t{:>30} [{:>8}] : {:6}/{:6} cc, {:4} ns, {:2} calls",
          name,
          cacheFlush? "UNCACHED" : "CACHED",
          s.last,
          s.avg,
          s.ns,
          s.iterations);
#   endif
#else
    (void)name; (void)cacheFlush; (void)s;
#endif
}

template<typename... Args>
SHZ_NO_INLINE
std::pair<uint64_t, uint64_t> benchmark(auto res, const char* name, auto&& function, Args&&... args) noexcept {
#if SHZ_TARGET == SHZ_SH4
    const benchmark_stats uncached = benchmark_measure<true>(res, function, args...);
    benchmark_print(name, true, uncached);
    const uint64_t uncachedCycles = uncached.cycles;
#else
    const uint64_t uncachedCycles = 0;
#endif
    const benchmark_stats cached = benchmark_measure<false>(res, function, args...);
    benchmark_print(name, false, cached);

    return std::make_pair(uncachedCycles, cached.cycles);
}

#define bench_fn(f) ([&](auto&&... bench_args_) -> decltype(auto) { return f(std::forward<decltype(bench_args_)>(bench_args_)...); })

#define benchmark(res, f, ...) (benchmark)(res, #f, f __VA_OPT__(,) __VA_ARGS__)

struct benchmark_cmp_result {
    uint64_t             shzUncached;
    uint64_t             refUncached;
    uint64_t             shzCached;
    uint64_t             refCached;
    float                uncachedGainz;
    float                cachedGainz;
    shz_benchmark_result gainz;
};

inline benchmark_cmp_result benchmark_cmp_last{};

struct benchmark_tolerance {
    float    pctCached     = 0.05f;
    float    clearCached   = 0.08f;
    uint64_t absCached     = 10;
    float    pctUncached   = 0.05f;
    float    clearUncached = 0.08f;
    uint64_t absUncached   = 10;
};

inline constexpr benchmark_tolerance benchmark_tolerance_guarded{ .clearCached = 0.15f, .clearUncached = 0.15f };

template<typename R, bool Quiet = false, benchmark_tolerance Tol = benchmark_tolerance{},
         typename ShzFn, typename RefFn, typename... Args>
SHZ_NO_INLINE
bool benchmark_cmp(const char* shzName, ShzFn&& shzFn,
                   const char* refName, RefFn&& refFn,
                   Args&&... args) noexcept
{
    benchmark_stats shzUncache{}, shzCache{}, refUncache{}, refCache{};

    auto measure = [&]<bool CacheFlush>(auto res, benchmark_stats& shzBest, benchmark_stats& refBest) {
        for(unsigned round = 0; round < BENCHMARK_CMP_ROUNDS; ++round) {
            benchmark_stats shzCur, refCur;

            auto measure_copy = [&](auto&& fn) {
                return (round & 2)? benchmark_measure<CacheFlush, 1>(res, fn, args...)
                                  : benchmark_measure<CacheFlush, 0>(res, fn, args...);
            };

            if(round & 1) {
                refCur = measure_copy(refFn);
                shzCur = measure_copy(shzFn);
            } else {
                shzCur = measure_copy(shzFn);
                refCur = measure_copy(refFn);
            }

            if(!round || shzCur.cycles < shzBest.cycles) shzBest = shzCur;
            if(!round || refCur.cycles < refBest.cycles) refBest = refCur;
        }
    };

    auto run = [&](auto res) {
#if SHZ_TARGET == SHZ_SH4
        measure.template operator()<true>(res, shzUncache, refUncache);
#endif
        measure.template operator()<false>(res, shzCache, refCache);
    };

    if constexpr(std::same_as<R, void> || std::same_as<R, std::nullptr_t>) {
        run(nullptr);
    } else {
        volatile R result;
        run(&result);
    }

    if constexpr(!Quiet) {
#if SHZ_TARGET == SHZ_SH4
        benchmark_print(shzName, true,  shzUncache);
#endif
        benchmark_print(shzName, false, shzCache);
#if SHZ_TARGET == SHZ_SH4
        benchmark_print(refName, true,  refUncache);
#endif
        benchmark_print(refName, false, refCache);
    }

#if SHZ_TARGET == SHZ_SH4
    const uint64_t shzUncacheCyc = shzUncache.cycles;
    const uint64_t shzCacheCyc   = shzCache.cycles;
    const uint64_t refUncacheCyc = refUncache.cycles;
    const uint64_t refCacheCyc   = refCache.cycles;
#else
    const uint64_t shzUncacheCyc = shzUncache.ns;
    const uint64_t shzCacheCyc   = shzCache.ns;
    const uint64_t refUncacheCyc = refUncache.ns;
    const uint64_t refCacheCyc   = refCache.ns;
#endif

    benchmark_cmp_last = { shzUncacheCyc, refUncacheCyc, shzCacheCyc, refCacheCyc,
                           1.0f, 1.0f, SHZ_BENCHMARK_EQUAL };

#ifndef SHZ_DISABLE_BENCHMARKS
    float cacheGainz   = shzCacheCyc?
        (static_cast<float>(refCacheCyc) / static_cast<float>(shzCacheCyc)) : 1.0f;

#   if SHZ_TARGET == SHZ_SH4
    float uncacheGainz = shzUncacheCyc?
        (static_cast<float>(refUncacheCyc) / static_cast<float>(shzUncacheCyc)) : 1.0f;
#   else
    float uncacheGainz = cacheGainz;
#   endif

    // Ratios within this band of 1.0 are indistinguishable from the kind of
    // incidental code-layout/scheduling noise we've repeatedly measured
    // (a few cycles out of a few dozen), not a genuine win or regression.
    //
    // A pure percentage tolerance breaks down at small absolute magnitudes:
    // a 1-cycle swing on a ~20-cycle function is "5%", identical noise on a
    // bigger function is invisible. So we also allow a small fixed cycle
    // tolerance -- noise if EITHER condition is met. Values are set from
    // real measured cases: set_translation's cached 20-vs-19 (1 cycle) and
    // uncached 114-vs-105 (9 cycles) are noise; scale_reverse's cached
    // 63-vs-45 (18 cycles, 28%) is a genuine regression that must still
    // trip a LOSSEZ, so the CACHED absolute tolerance stays well under that.
    //
    // CACHED and UNCACHED get separate budgets, because they have different
    // noise floors. CACHED is deterministic: set_scale's shz and glm closures
    // were verified byte-for-byte identical in compiled output, and CACHED
    // measured them dead equal (36/36cc) on real hardware -- so its tolerance
    // stays tight. UNCACHED is not deterministic in the same way: those same
    // two byte-identical closures still measured a stable ~20-cycle gap
    // (152-vs-132cc), reproducible across separate runs, because UNCACHED's
    // full icache/dcache flush before every call leaves the SDRAM controller's
    // open row/bus-arbitration state dependent on whichever closure happened
    // to run first -- real hardware jitter inherent to the cold-cache
    // methodology, not a code regression. UNCACHED's absolute budget is set
    // wide enough to absorb that.
    //
    // The absolute budget only shields SMALL relative swings, though: past a
    // clear percentage margin, a result is a real win/loss no matter how few
    // cycles it amounts to (get_scale's cached 76-vs-69, 7 cycles but 10%,
    // is a GAINZ; set_scale's uncached 152-vs-132, 15%, stays under the
    // wider UNCACHED margin and remains noise).
    constexpr float    BENCHMARK_TOLERANCE_PCT_CACHED   = Tol.pctCached;
    constexpr float    BENCHMARK_CLEAR_PCT_CACHED       = Tol.clearCached;
    constexpr uint64_t BENCHMARK_TOLERANCE_ABS_CACHED   = Tol.absCached;
    constexpr float    BENCHMARK_TOLERANCE_PCT_UNCACHED = Tol.pctUncached;
    constexpr float    BENCHMARK_CLEAR_PCT_UNCACHED     = Tol.clearUncached;
    constexpr uint64_t BENCHMARK_TOLERANCE_ABS_UNCACHED = Tol.absUncached;

    shz_benchmark_result gainz;

    enum axis { WORSE, NOISE, BETTER };
    auto classify = [](float g, uint64_t shzCyc, uint64_t refCyc, float pctTol, float clearPct, uint64_t absTol) {
        uint64_t absDiff = (shzCyc > refCyc) ? (shzCyc - refCyc) : (refCyc - shzCyc);
        float    pctDiff = (g > 1.0f) ? (g - 1.0f) : (1.0f / g - 1.0f);
        if(pctDiff <= pctTol) return NOISE;
        if(absDiff <= absTol && pctDiff <= clearPct) return NOISE;
        return (g > 1.0f) ? BETTER : WORSE;
    };

    axis cacheAxis   = classify(cacheGainz,   shzCacheCyc,   refCacheCyc,
                                BENCHMARK_TOLERANCE_PCT_CACHED, BENCHMARK_CLEAR_PCT_CACHED,
                                BENCHMARK_TOLERANCE_ABS_CACHED);
    axis uncacheAxis = classify(uncacheGainz, shzUncacheCyc, refUncacheCyc,
                                BENCHMARK_TOLERANCE_PCT_UNCACHED, BENCHMARK_CLEAR_PCT_UNCACHED,
                                BENCHMARK_TOLERANCE_ABS_UNCACHED);

    if(shz_equalf(cacheGainz, 1.0f) && shz_equalf(uncacheGainz, 1.0f)) {
        gainz = SHZ_BENCHMARK_EQUAL;
    } else if((cacheAxis == BETTER && uncacheAxis != WORSE) || (cacheAxis != WORSE && uncacheAxis == BETTER)) {
        gainz = SHZ_BENCHMARK_GAINZ;
    } else if(cacheAxis == NOISE && uncacheAxis == NOISE) {
        gainz = SHZ_BENCHMARK_APPROX;
    } else if(cacheAxis == WORSE && uncacheAxis != BETTER) {
        gainz = SHZ_BENCHMARK_LOSSEZ;
    } else {
        gainz = SHZ_BENCHMARK_SKETCH;
    }

    benchmark_cmp_last.uncachedGainz = uncacheGainz;
    benchmark_cmp_last.cachedGainz   = cacheGainz;
    benchmark_cmp_last.gainz         = gainz;

    if constexpr(Quiet)
        return true;

    const GBL_RESULT result = GblTestScenario_reportResult(GBL_TEST_SCENARIO(GBL_CTX_CONTEXT()),
                                                           SHZ_BENCHMARK_RESULT_GROUP,
                                                           SHZ_BENCHMARK_RESULT_TYPE,
                                                           gainz,
#   if SHZ_TARGET == SHZ_SH4
                                                           "%.4fx / %.4fx [UNCACHED / CACHED]",
                                                           uncacheGainz, cacheGainz);
#   else
                                                           "%.4fx [WALL CLOCK]", cacheGainz);
#   endif
    if(!GBL_RESULT_SUCCESS(result)) return false;

#   if SHZ_BACKEND == SHZ_SH4
    return gainz != SHZ_BENCHMARK_LOSSEZ;
#   else
    return true;
#   endif
#else
    return true;
#endif
}

#define benchmark_cmp(retType, shzFn, refFn, ...) (benchmark_cmp<retType>)(#shzFn, shzFn, #refFn, refFn __VA_OPT__(,) __VA_ARGS__)

union shz_glm_mat4 {
    shz::mat4x4 shz;
    mat4        glm;
};

union shz_glm_vec2 {
    shz::vec2 shz;
    vec2      glm;
};

union shz_glm_vec3 {
    shz::vec3 shz;
    vec3      glm;
};

union shz_glm_vec4 {
    shz::vec4 shz;
    vec4      glm;
};

#endif
