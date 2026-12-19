#ifndef SHZ_MEMCPY_PLOT_HPP
#define SHZ_MEMCPY_PLOT_HPP

#if __has_include("shz_memcpy_plot_pad.inc")
#   include "shz_memcpy_plot_pad.inc"
#endif

#include "shz_test.hpp"
#include "sh4zam/shz_mem.hpp"
#include "shz_memcpy_lz4.h"
#include "lz4.h"

#include <string>
#include <format>
#include <utility>
#include <algorithm>
#include <cstdio>
#include <cstring>

#if SHZ_BACKEND == SHZ_SH4
#   include <fastmem/fastmem.h>
#endif

struct memcpy_plot {
    static constexpr size_t SMALL_MAX   = 256;
    static constexpr size_t LARGE_MAX   = 3968;
    static constexpr size_t LARGE_STEP  = 128;
    static constexpr size_t LARGE_COUNT = (LARGE_MAX - SMALL_MAX) / LARGE_STEP + 1;
    static constexpr size_t PAD         = 64;
    static constexpr size_t offsets[]   = { 0, 1, 2, 4, 8, 16 };
    static constexpr size_t align_sizes[] = { 8, 32, 96 };
    static constexpr size_t mid_sizes[]   = { 32, 64, 96, 128, 160, 192, 224, 256 };
#if SHZ_TARGET == SHZ_SH4
    static constexpr const char* path   = "/pc/shz_memcpy.csv";
    static constexpr const char* unit   = "cycles";
#else
    static constexpr const char* path   = "shz_memcpy.csv";
    static constexpr const char* unit   = "ns";
#endif

    static constexpr size_t BUF         = LARGE_MAX + 2 * PAD;
    static constexpr size_t OC_SIZE     = 16 * 1024;
    static constexpr size_t STACK_BELOW = 3 * 1024;
    static constexpr size_t STACK_ABOVE = 512;

    static_assert(2 * BUF + STACK_BELOW + STACK_ABOVE + 32 <= OC_SIZE);
    static_assert(!(BUF % 32));

    alignas(OC_SIZE) static inline uint8_t arena[2 * OC_SIZE];
    static inline uint8_t* srcbuf = nullptr;
    static inline uint8_t* dstbuf = nullptr;

    static constexpr size_t LZ4_BYTES = 64 * 1024;
    static constexpr size_t LZ4_BOUND = LZ4_COMPRESSBOUND(LZ4_BYTES);

    alignas(32) static inline char lz4_src[LZ4_BYTES];
    alignas(32) static inline char lz4_cmp[LZ4_BOUND];
    alignas(32) static inline char lz4_dst[LZ4_BYTES];

    std::string csv       = "workload,function,size_args,src_align,dst_align,bytes,uncached,cached,unit\n";
    unsigned    rows      = 0;
    unsigned    failCount = 0;

    memcpy_plot() {
        uint8_t probe;
        asm volatile("" : : "r"(&probe) : "memory");
        const uintptr_t sp   = reinterpret_cast<uintptr_t>(&probe) & (OC_SIZE - 1);
        const uintptr_t base = ((sp + STACK_ABOVE + 31) & ~uintptr_t(31)) & (OC_SIZE - 1);

        srcbuf = arena + base;
        dstbuf = srcbuf + BUF;
        gblRandBuffer(srcbuf, BUF);

        std::println("\tmemcpy_plot: OC index sp {:#06x} src {:#06x} dst {:#06x}",
                     sp, base, (base + BUF) & (OC_SIZE - 1));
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

    void record(const char* workload, const char* func, const char* sizeArgs,
                size_t soff, size_t doff, size_t bytes, auto&& fn, auto... extra) {
        uint8_t*       d = dstbuf + PAD + doff;
        const uint8_t* s = srcbuf + PAD + soff;

        memset(dstbuf, 0xAA, BUF);
        fn(static_cast<void*>(d), static_cast<const void*>(s), extra...);

        bool ok = !::memcmp(d, s, bytes);
        for(size_t i = 0; i < BUF; ++i)
            if((i < PAD + doff || i >= PAD + doff + bytes) && dstbuf[i] != 0xAA)
                ok = false;

        if(!ok && ++failCount <= 8)
            std::println("FAIL {} ({}) src+{} dst+{} n={}", func, sizeArgs, soff, doff, bytes);

        const auto [uncached, cached] = measure(fn, static_cast<void*>(d), static_cast<const void*>(s), extra...);

        csv += std::format("{},{},{},{},{},{},{},{},{}\n", workload, func, sizeArgs,
                           soff? soff : 32, doff? doff : 32, bytes, uncached, cached, unit);
        ++rows;
    }

    void runtime(const char* workload, size_t soff, size_t doff, size_t bytes) {
        record(workload, "shz_memcpy", "runtime", soff, doff, bytes,
               [](void* d, const void* s, size_t n) { return shz::memcpy(d, s, n); }, bytes);
        record(workload, "memcpy", "runtime", soff, doff, bytes,
               [](void* d, const void* s, size_t n) { return ::memcpy(d, s, n); }, bytes);
#if SHZ_BACKEND == SHZ_SH4
        record(workload, "memcpy_fast", "runtime", soff, doff, bytes,
               [](void* d, const void* s, size_t n) { return memcpy_fast(d, s, n); }, bytes);
#endif
    }

    template<size_t N>
    void constant(const char* workload, size_t soff, size_t doff) {
        record(workload, "shz_memcpy", "const", soff, doff, N,
               [](void* d, const void* s) { return shz::memcpy(d, s, N); });
        record(workload, "memcpy", "const", soff, doff, N,
               [](void* d, const void* s) { return ::memcpy(d, s, N); });
#if SHZ_BACKEND == SHZ_SH4
        record(workload, "memcpy_fast", "const", soff, doff, N,
               [](void* d, const void* s) { return memcpy_fast(d, s, N); });
#endif
    }

    template<typename T, size_t N>
    void typed(const char* workload) {
        record(workload, "shz_memcpy", "const", 0, 0, N,
               [](void* d, const void* s) { return shz::memcpy(static_cast<T*>(d), static_cast<const T*>(s), N); });
        record(workload, "memcpy", "const", 0, 0, N,
               [](void* d, const void* s) { return ::memcpy(static_cast<T*>(d), static_cast<const T*>(s), N); });
#if SHZ_BACKEND == SHZ_SH4
        record(workload, "memcpy_fast", "const", 0, 0, N,
               [](void* d, const void* s) { return memcpy_fast(static_cast<T*>(d), static_cast<const T*>(s), N); });
#endif
    }

    template<size_t First, size_t... Is>
    void small_const(std::index_sequence<Is...>) {
        (constant<First + Is>("small", 0, 0), ...);
    }

    void run_typed();
    void run_small_const_0();
    void run_small_const_1();
    void run_small_const_2();
    void run_small_const_3();
    void run_large_const(size_t soff, size_t doff);
    void run_smallalign_const(size_t soff, size_t doff);
    void run_midalign_const(size_t soff, size_t doff);
    void run_lz4();

    bool run() {
        run_typed();
        std::println("\tmemcpy_plot: typed const done");

        for(size_t n = 1; n <= SMALL_MAX; ++n) {
            runtime("small", 0, 0, n);
            if(!(n % 32))
                std::println("\tmemcpy_plot: small runtime {}/{}", n, SMALL_MAX);
        }

        run_small_const_0();
        run_small_const_1();
        run_small_const_2();
        run_small_const_3();
        std::println("\tmemcpy_plot: small const done");

        for(size_t soff : offsets)
            for(size_t doff : offsets) {
                for(size_t n : align_sizes)
                    runtime("smallalign", soff, doff, n);

                run_smallalign_const(soff, doff);
            }
        std::println("\tmemcpy_plot: smallalign done");

        for(size_t soff : offsets)
            for(size_t doff : offsets) {
                for(size_t n : mid_sizes)
                    runtime("midalign", soff, doff, n);

                run_midalign_const(soff, doff);
            }
        std::println("\tmemcpy_plot: midalign done");

        for(size_t soff : offsets)
            for(size_t doff : offsets) {
                for(size_t n = SMALL_MAX; n <= LARGE_MAX; n += LARGE_STEP)
                    runtime("large", soff, doff, n);

                run_large_const(soff, doff);

                std::println("\tmemcpy_plot: large src_align {} dst_align {} done",
                             soff? soff : 32, doff? doff : 32);
            }

        run_lz4();
        std::println("\tmemcpy_plot: lz4 done");

        FILE*      file  = fopen(path, "w");
        const bool wrote = file && fwrite(csv.data(), 1, csv.size(), file) == csv.size();
        if(file)
            fclose(file);

        std::println("\tmemcpy_plot: {} rows written to {}", rows, path);

        if(failCount)
            std::println("\tmemcpy_plot: {} copies FAILED verification", failCount);

        return !failCount && wrote;
    }
};

#endif
