#ifndef SHZ_MEMSET_PLOT_HPP
#define SHZ_MEMSET_PLOT_HPP

#if __has_include("shz_memset_plot_pad.inc")
#   include "shz_memset_plot_pad.inc"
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

struct alignas(8) memset_a8 { uint8_t bytes[8]; };

struct memset_op_shz {
    static constexpr const char* name = "shz_memset";
    SHZ_FORCE_INLINE static void* call(auto* d, int v, size_t n) { return shz::memset(d, v, n); }
};

struct memset_op_libc {
    static constexpr const char* name = "memset";
    SHZ_FORCE_INLINE static void* call(auto* d, int v, size_t n) { return ::memset(d, v, n); }
};

#if SHZ_BACKEND == SHZ_SH4
struct memset_op_fast {
    static constexpr const char* name = "memset_fast";
    SHZ_FORCE_INLINE static void* call(auto* d, int v, size_t n) { return memset_fast(d, v, n); }
};
#endif

struct memset_plot {
    static constexpr size_t SMALL_MAX     = 256;
    static constexpr size_t SMALL_CHUNK   = 32;
    static constexpr size_t LARGE_STEP    = 256;
    static constexpr size_t LARGE_COUNT   = 32;
    static constexpr size_t LARGE_MAX     = LARGE_STEP * LARGE_COUNT;
    static constexpr size_t TYPED_MAX     = 64;
    static constexpr size_t PAD           = 64;
    static constexpr size_t offsets[]       = { 0, 1, 2, 3, 4, 8, 16, 31 };
    static constexpr size_t large_offsets[] = { 0, 1, 4 };
    static constexpr size_t align_sizes[]   = { 4, 7, 8, 12, 16, 24, 32, 48, 64, 96, 128, 192, 256, 512, 1024, 4096 };
    static constexpr size_t typed_sizes[]   = { 1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17, 18,
                                                19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 40, 48, 56, 64 };
    static constexpr int    CONST_VALUE   = 0;
    static constexpr int    RUNTIME_VALUE = 0x5C;
    static constexpr int    POISON        = 0xAA;
#if SHZ_TARGET == SHZ_SH4
    static constexpr const char* path     = "/pc/shz_memset.csv";
    static constexpr const char* unit     = "cycles";
#else
    static constexpr const char* path     = "shz_memset.csv";
    static constexpr const char* unit     = "ns";
#endif

    static constexpr size_t BUF         = LARGE_MAX + 2 * PAD;
    static constexpr size_t OC_SIZE     = 16 * 1024;
    static constexpr size_t STACK_BELOW = 3 * 1024;
    static constexpr size_t STACK_ABOVE = 512;

    static_assert(BUF + STACK_BELOW + STACK_ABOVE + 32 <= OC_SIZE);
    static_assert(!(BUF % 32));

    alignas(OC_SIZE) static inline uint8_t arena[2 * OC_SIZE];
    static inline uint8_t* dstbuf = nullptr;

    std::string csv       = "workload,function,size_args,value_args,dst_offset,bytes,uncached,cached,unit\n";
    unsigned    rows      = 0;
    unsigned    failCount = 0;

    memset_plot() {
        uint8_t probe;
        asm volatile("" : : "r"(&probe) : "memory");
        const uintptr_t sp   = reinterpret_cast<uintptr_t>(&probe) & (OC_SIZE - 1);
        const uintptr_t base = ((sp + STACK_ABOVE + 31) & ~uintptr_t(31)) & (OC_SIZE - 1);

        dstbuf = arena + base;

        std::println("\tmemset_plot: OC index sp {:#06x} dst {:#06x}", sp, base);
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
        const char* valueArgs;
        size_t      doff;
        size_t      bytes;
        int         value;
    };

    void verify(const sample& s, const void* returned);
    void emit(const sample& s, uint64_t uncached, uint64_t cached);

    void record(const sample& s, auto&& fn, auto... extra) {
        void* d = dstbuf + PAD + s.doff;

        (::memset)(dstbuf, POISON, BUF);
        verify(s, fn(d, extra...));

        const auto [uncached, cached] = measure(fn, d, extra...);
        emit(s, uncached, cached);
    }

    template<typename T, typename Op>
    void runtime_op(const char* workload, size_t doff, size_t bytes) {
        record({ workload, Op::name, "runtime", "runtime", doff, bytes, RUNTIME_VALUE },
               [](void* d, int v, size_t n) { return Op::call(static_cast<T*>(d), v, n); }, RUNTIME_VALUE, bytes);
        record({ workload, Op::name, "runtime", "const", doff, bytes, CONST_VALUE },
               [](void* d, size_t n) { return Op::call(static_cast<T*>(d), CONST_VALUE, n); }, bytes);
    }

    template<typename T, size_t N, typename Op>
    void constant_op(const char* workload, size_t doff) {
        record({ workload, Op::name, "const", "runtime", doff, N, RUNTIME_VALUE },
               [](void* d, int v) { return Op::call(static_cast<T*>(d), v, N); }, RUNTIME_VALUE);
        record({ workload, Op::name, "const", "const", doff, N, CONST_VALUE },
               [](void* d) { return Op::call(static_cast<T*>(d), CONST_VALUE, N); });
    }

    template<typename T = void>
    void runtime(const char* workload, size_t doff, size_t bytes) {
        runtime_op<T, memset_op_shz>(workload, doff, bytes);
        runtime_op<T, memset_op_libc>(workload, doff, bytes);
#if SHZ_BACKEND == SHZ_SH4
        runtime_op<T, memset_op_fast>(workload, doff, bytes);
#endif
    }

    template<size_t N, typename T = void>
    void constant(const char* workload, size_t doff) {
        constant_op<T, N, memset_op_shz>(workload, doff);
        constant_op<T, N, memset_op_libc>(workload, doff);
#if SHZ_BACKEND == SHZ_SH4
        constant_op<T, N, memset_op_fast>(workload, doff);
#endif
    }

    template<size_t Chunk> void run_small_const();
    template<size_t>       void run_align_const(size_t doff);
    template<size_t>       void run_large_const(size_t doff);
    template<typename T>   void run_typed_const(const char* workload);

    bool run();
};

#endif
