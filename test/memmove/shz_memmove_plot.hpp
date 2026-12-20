#ifndef SHZ_MEMMOVE_PLOT_HPP
#define SHZ_MEMMOVE_PLOT_HPP

#if __has_include("shz_memmove_plot_pad.inc")
#   include "shz_memmove_plot_pad.inc"
#endif

#include "shz_test.hpp"
#include "sh4zam/shz_mem.hpp"

#include <string>
#include <format>
#include <utility>
#include <algorithm>
#include <cstdio>
#include <cstring>

#if SHZ_BACKEND == SHZ_SH4
#   include <fastmem/fastmem.h>
#endif

struct memmove_op_shz {
    static constexpr const char* name = "shz_memmove";
    SHZ_FORCE_INLINE static void* call(void* d, const void* s, size_t n) { return shz::memmove(d, s, n); }
};

struct memmove_op_libc {
    static constexpr const char* name = "memmove";
    SHZ_FORCE_INLINE static void* call(void* d, const void* s, size_t n) { return ::memmove(d, s, n); }
};

#if SHZ_BACKEND == SHZ_SH4
struct memmove_op_fast {
    static constexpr const char* name = "memmove_fast";
    SHZ_FORCE_INLINE static void* call(void* d, const void* s, size_t n) { return memmove_fast(d, s, n); }
};
#endif

struct memmove_plot {
    static constexpr size_t    SMALL_MAX  = 256;
    static constexpr size_t    LARGE_STEP = 128;
    static constexpr size_t    LARGE_MAX  = 4096;
    static constexpr size_t    PAD        = 64;
    static constexpr ptrdiff_t APART      = LARGE_MAX + 128;
    static constexpr ptrdiff_t deltas[]       = { APART, -APART, 4, -4, 2, -2, 1, -1 };
    static constexpr ptrdiff_t shift_deltas[] = { 1, 2, 3, 4, 8, 16, 31, 32, 64, 128, APART };
    static constexpr ptrdiff_t align_deltas[] = { 32, -32 };
    static constexpr size_t    offsets[]      = { 0, 1, 2, 3, 4, 8, 16, 31 };
    static constexpr size_t    sizes[]        = { 8, 16, 24, 32, 48, 64, 96, 128, 192, 256, 512, 1024, 4096 };
#if SHZ_TARGET == SHZ_SH4
    static constexpr const char* path     = "/pc/shz_memmove.csv";
    static constexpr const char* unit     = "cycles";
#else
    static constexpr const char* path     = "shz_memmove.csv";
    static constexpr const char* unit     = "ns";
#endif

    static constexpr size_t BUF         = 2 * PAD + APART + LARGE_MAX + 32;
    static constexpr size_t OC_SIZE     = 16 * 1024;
    static constexpr size_t STACK_BELOW = 3 * 1024;
    static constexpr size_t STACK_ABOVE = 512;

    static_assert(BUF + STACK_BELOW + STACK_ABOVE + 32 <= OC_SIZE);
    static_assert(!(BUF % 32));

    alignas(OC_SIZE) static inline uint8_t arena[2 * OC_SIZE];
    static inline uint8_t  pristine[BUF];
    static inline uint8_t* buffer = nullptr;

    std::string csv       = "workload,function,size_args,src_offset,delta,bytes,uncached,cached,unit\n";
    unsigned    rows      = 0;
    unsigned    failCount = 0;

    memmove_plot() {
        uint8_t probe;
        asm volatile("" : : "r"(&probe) : "memory");
        const uintptr_t sp   = reinterpret_cast<uintptr_t>(&probe) & (OC_SIZE - 1);
        const uintptr_t base = ((sp + STACK_ABOVE + 31) & ~uintptr_t(31)) & (OC_SIZE - 1);

        buffer = arena + base;

        for(size_t i = 0; i < BUF; ++i)
            pristine[i] = uint8_t(i * 167 + (i >> 8) * 13 + 5);

        std::println("\tmemmove_plot: OC index sp {:#06x} buffer {:#06x}", sp, base);
    }

    static std::pair<uint64_t, uint64_t> measure(auto&& fn, auto... args) {
        std::remove_cvref_t<decltype(fn(args...))> volatile result;
        uint64_t       uncached = UINT64_MAX;
        uint64_t       cached   = UINT64_MAX;

        for(unsigned round = 0; round < BENCHMARK_CMP_ROUNDS; ++round) {
#if SHZ_TARGET == SHZ_SH4
            uncached = std::min(uncached, benchmark_measure<true>(&result, fn, args...).cycles);
            cached   = std::min(cached,   benchmark_measure<false>(&result, fn, args...).cycles);
#else
            cached   = std::min(cached,   benchmark_measure<false>(&result, fn, args...).ns);
#endif
        }
#if SHZ_TARGET != SHZ_SH4
        uncached = 0;
#endif
        return { uncached, cached };
    }

    struct sample {
        const char* workload;
        const char* func;
        const char* sizeArgs;
        size_t      soff;
        ptrdiff_t   delta;
        size_t      bytes;

        size_t src() const { return PAD + soff + (delta < 0? -delta : 0); }
        size_t dst() const { return src() + delta; }
    };

    void verify(const sample& s, const void* returned);
    void emit(const sample& s, uint64_t uncached, uint64_t cached);

    void record(const sample& s, auto&& fn, auto... extra) {
        void*       dst = buffer + s.dst();
        const void* src = buffer + s.src();

        (::memcpy)(buffer, pristine, BUF);
        verify(s, fn(dst, src, extra...));

        const auto [uncached, cached] = measure(fn, dst, src, extra...);
        emit(s, uncached, cached);
    }

    template<typename Op>
    void runtime_op(const char* workload, size_t soff, ptrdiff_t delta, size_t bytes) {
        record({ workload, Op::name, "runtime", soff, delta, bytes },
               [](void* d, const void* s, size_t n) { return Op::call(d, s, n); }, bytes);
    }

    template<size_t N, typename Op>
    void constant_op(const char* workload, size_t soff, ptrdiff_t delta) {
        record({ workload, Op::name, "const", soff, delta, N },
               [](void* d, const void* s) { return Op::call(d, s, N); });
    }

    void runtime(const char* workload, size_t soff, ptrdiff_t delta, size_t bytes) {
        runtime_op<memmove_op_shz>(workload, soff, delta, bytes);
        runtime_op<memmove_op_libc>(workload, soff, delta, bytes);
#if SHZ_BACKEND == SHZ_SH4
        runtime_op<memmove_op_fast>(workload, soff, delta, bytes);
#endif
    }

    template<size_t N>
    void constant(const char* workload, size_t soff, ptrdiff_t delta) {
        constant_op<N, memmove_op_shz>(workload, soff, delta);
        constant_op<N, memmove_op_libc>(workload, soff, delta);
#if SHZ_BACKEND == SHZ_SH4
        constant_op<N, memmove_op_fast>(workload, soff, delta);
#endif
    }

    bool run();
};

#endif
