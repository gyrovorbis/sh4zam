#include "shz_test_scenario.h"
#include "shz_test.hpp"
#include "sh4zam/shz_mem.hpp"

#include <string>
#include <utility>
#include <cstdio>

#if SHZ_BACKEND == SHZ_SH4
#   include <fastmem/fastmem.h>
#endif

#define GBL_SELF_TYPE   shz_mem_test_suite

#define BUFFER_SIZE     (4 * 1024)
#define PADDING         1024

GBL_TEST_FIXTURE_NONE
GBL_TEST_INIT_NONE
GBL_TEST_FINAL_NONE

template<size_t Bytes, size_t Align, size_t Pad>
struct MemcpyBuffer {
                   std::array<uint8_t, Pad>   prepad;
    alignas(Align) std::array<uint8_t, Bytes> buffer;
                   std::array<uint8_t, Pad>   postpad;
};

template<size_t Bytes, size_t SrcAlign, size_t DstAlign, size_t Pad>
bool memcpy_bench(auto&& pFn) {
    static MemcpyBuffer<Bytes, SrcAlign, Pad> src;
    static MemcpyBuffer<Bytes, DstAlign, Pad> dst;

    return (benchmark_cmp<void*>)("pFn", bench_fn(pFn), "memcpy", bench_fn(memcpy), dst.buffer.data(), src.buffer.data(), Bytes);
}

#if SHZ_BACKEND == SHZ_SH4
template<size_t Bytes, size_t SrcAlign, size_t DstAlign, size_t Pad>
bool sq_fast_cpy_bench(auto&& pFn) {
    static MemcpyBuffer<Bytes, SrcAlign, Pad> src;
    static MemcpyBuffer<Bytes, DstAlign, Pad> dst;

    return (benchmark_cmp<void*, false, benchmark_tolerance{ .pctCached = 0.12f, .clearCached = 0.12f }>)(
        "pFn", bench_fn(pFn),
        "sq_fast_cpy", [](void* d, const void* s, size_t n) {
            dcache_inval_range(reinterpret_cast<uintptr_t>(d), n);
            void* ret = sq_fast_cpy(sq_lock(d), s, n >> 5);
            sq_unlock();
            return ret;
        },
        dst.buffer.data(), src.buffer.data(), Bytes);
}
#endif

template<size_t Bytes, size_t SrcAlign, size_t DstAlign, size_t Pad>
bool memcpy_verify(auto&& pFn) {
    static MemcpyBuffer<Bytes, SrcAlign, Pad> src;
    static MemcpyBuffer<Bytes, DstAlign, Pad> dst;

    gblRandBuffer(src.prepad.data(),  Pad);
    gblRandBuffer(src.buffer.data(),  Bytes);
    gblRandBuffer(src.postpad.data(), Pad);

    for(auto& c : dst.prepad ) c = 0;
    gblRandBuffer(dst.buffer.data(),  Bytes);
    for(auto& c : dst.postpad) c = 0;

    pFn(dst.buffer.data(), src.buffer.data(), Bytes);

    for(auto c : dst.prepad)
        if(c) return false;
    for(auto c : dst.postpad)
        if(c) return false;
    for(unsigned b = 0; b < Bytes; ++b)
        if(dst.buffer[b] != src.buffer[b])
            return false;

    return true;
}

GBL_TEST_CASE(memcpy1)
    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 1, 1, PADDING>)(shz::memcpy1));
    memcpy_bench <BUFFER_SIZE, 1, 1, PADDING>(shz::memcpy1);
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy2)
    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 2, 2, PADDING>)(shz::memcpy2));
    GBL_TEST_VERIFY((memcpy_bench <BUFFER_SIZE, 2, 2, PADDING>)(shz::memcpy2));
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy4)
    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 4, 4, PADDING>)(shz::memcpy4));
    GBL_TEST_VERIFY((memcpy_bench <BUFFER_SIZE, 4, 4, PADDING>)(shz::memcpy4));
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy8)
    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 8, 8, PADDING>)(shz::memcpy8));
    GBL_TEST_VERIFY((memcpy_bench <BUFFER_SIZE, 8, 8, PADDING>)(shz::memcpy8));
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy32)
    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 8, 32, PADDING>)(shz::memcpy32));
    GBL_TEST_VERIFY((memcpy_bench <BUFFER_SIZE, 8, 32, PADDING>)(shz::memcpy32));
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy64)
    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 8, 32, PADDING>)(shz::memcpy64));
    GBL_TEST_VERIFY((memcpy_bench <BUFFER_SIZE, 8, 32, PADDING>)(shz::memcpy64));
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy128)
    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 8, 32, PADDING>)(shz::memcpy128));
    GBL_TEST_VERIFY((memcpy_bench <BUFFER_SIZE, 8, 32, PADDING>)(shz::memcpy128));
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy)
    void* (*volatile function)(void*, const void*, size_t) = shz_memcpy;
    auto shz_memcpy_ = [](void* d, const void* s, size_t n) { return shz::memcpy(d, s, n); };

    auto typed = []<typename D, typename S, size_t... Ns>(std::index_sequence<Ns...>) {
        alignas(32) static uint8_t srcbuf[2176];
        alignas(32) static uint8_t dstbuf[2176];
        bool ok = true;

        gblRandBuffer(srcbuf, sizeof(srcbuf));

        auto one = [&]<size_t N>(size_t soff, size_t doff) {
            memset(dstbuf, 0xAA, 64 + N);
            shz::memcpy(reinterpret_cast<D*>(dstbuf + 32 + doff),
                        reinterpret_cast<const S*>(srcbuf + 32 + soff), N);

            bool good = !::memcmp(dstbuf + 32 + doff, srcbuf + 32 + soff, N);
            for(size_t i = 0; i < 64 + N; ++i)
                if((i < 32 + doff || i >= 32 + doff + N) && dstbuf[i] != 0xAA)
                    good = false;

            if(!good)
                std::println("FAIL typed memcpy N={} soff={} doff={} sizeof(D)={} sizeof(S)={}",
                             N, soff, doff, sizeof(D), sizeof(S));
            ok &= good;
        };

        for(size_t soff = 0; soff < 4; soff += alignof(S))
            for(size_t doff = 0; doff < 4; doff += alignof(D))
                (one.template operator()<Ns>(soff, doff), ...);

        return ok;
    };

    using sizes_ = std::index_sequence<0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 12, 15, 16, 17, 20, 22,
                                       31, 32, 33, 63, 64, 65, 66, 100, 128, 129, 130,
                                       256, 1536, 2051>;

    auto runtime = [](std::initializer_list<unsigned> offsets, std::initializer_list<unsigned> sizes) {
        constexpr unsigned PAD_ = 64;

        alignas(32) static uint8_t srcbuf[2 * PAD_ + 32 + 2051];
        alignas(32) static uint8_t dstbuf[2 * PAD_ + 32 + 2051];
        alignas(32) static uint8_t refbuf[2 * PAD_ + 32 + 2051];

        for(unsigned i = 0; i < sizeof(srcbuf); ++i)
            srcbuf[i] = static_cast<uint8_t>(i * 31u + 17u);

        unsigned failCount = 0;

        for(unsigned soff : offsets)
            for(unsigned doff : offsets)
                for(unsigned n : sizes) {
                    const unsigned window = 2 * PAD_ + 32 + n;

                    memset(dstbuf, 0xAA, window);
                    memset(refbuf, 0xAA, window);

                    shz::memcpy(dstbuf + PAD_ + doff, srcbuf + PAD_ + soff, n);
                    ::memcpy(refbuf + PAD_ + doff, srcbuf + PAD_ + soff, n);

                    if(::memcmp(dstbuf, refbuf, window) && ++failCount <= 8)
                        std::println("FAIL memcpy soff={} doff={} n={}", soff, doff, n);
                }

        return !failCount;
    };

    auto bench = []<size_t Bytes, size_t SrcOff, size_t DstOff>(const char* name, auto&& fn) {
        alignas(32) static uint8_t srcbuf[Bytes + 64];
        alignas(32) static uint8_t dstbuf[Bytes + 64];

        return (benchmark_cmp<void*>)(
            name, fn,
            "memcpy", [](void* d, const void* s, size_t n) { return ::memcpy(d, s, n); },
            dstbuf + DstOff, srcbuf + SrcOff, Bytes);
    };

    GBL_TEST_VERIFY((typed.template operator()<float,    uint16_t>(sizes_{})));
    GBL_TEST_VERIFY((typed.template operator()<uint16_t, float   >(sizes_{})));
    GBL_TEST_VERIFY((typed.template operator()<float,    uint8_t >(sizes_{})));
    GBL_TEST_VERIFY((typed.template operator()<uint8_t,  float   >(sizes_{})));
    GBL_TEST_VERIFY((typed.template operator()<uint16_t, uint16_t>(sizes_{})));
    GBL_TEST_VERIFY((typed.template operator()<uint32_t, uint32_t>(sizes_{})));
    GBL_TEST_VERIFY((typed.template operator()<bool,     bool    >(sizes_{})));

    GBL_TEST_VERIFY(runtime({ 0, 1, 2, 3, 4, 5, 6, 7, 8, 12, 16, 20, 24, 28, 31 },
                            { 0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 17, 24, 31, 32, 33,
                              39, 63, 64, 65, 95, 100, 127, 128, 129, 159, 160, 255,
                              256, 257, 383, 512 }));
    GBL_TEST_VERIFY(runtime({ 0, 1, 2, 3, 4, 8, 16, 24 },
                            { 1023, 1535, 1536, 1537, 2048, 2051 }));

    bench.template operator()<  16,  0,  0>("shz::memcpy aligned       16", shz_memcpy_);
    bench.template operator()<  24,  1,  0>("shz::memcpy misaligned    24", shz_memcpy_);
    bench.template operator()< 100,  1,  0>("shz::memcpy misaligned   100", shz_memcpy_);
    bench.template operator()< 512,  0,  0>("shz::memcpy aligned      512", shz_memcpy_);
    bench.template operator()< 512,  0,  4>("shz::memcpy 4-off        512", shz_memcpy_);
    bench.template operator()< 512,  1,  1>("shz::memcpy same-phase   512", shz_memcpy_);
    bench.template operator()< 512,  2,  0>("shz::memcpy 2-off        512", shz_memcpy_);
    bench.template operator()< 512,  3, 17>("shz::memcpy 1/3-off      512", shz_memcpy_);
    bench.template operator()<  64,  0,  0>("shz::memcpy const a8      64",
        [](void* d, const void* s, size_t) {
            struct alignas(8) a8 { uint8_t b[8]; };
            return shz::memcpy(static_cast<a8*>(d), static_cast<const a8*>(s), 64);
        });

    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 8, 32, PADDING>)(shz_memcpy_));
    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 8, 32, PADDING>)([&](void* d, const void* s, size_t n) { return function(d, s, n); }));
    GBL_TEST_VERIFY((memcpy_bench <BUFFER_SIZE, 8, 32, PADDING>)(shz_memcpy_));
GBL_TEST_CASE_END

GBL_TEST_CASE(memmove)
    alignas(32) static uint8_t pristine[4096];
    alignas(32) static uint8_t expected[4096];
    alignas(32) static uint8_t actual[4096];
    constexpr size_t ORIGIN = 1536;

    auto shz_memmove_ = [](void* d, const void* s, size_t n) { return shz::memmove(d, s, n); };
    void* (*volatile function)(void*, const void*, size_t) = shz_memmove;

    gblRandBuffer(pristine, sizeof(pristine));

    auto verify = [&](const char* name, size_t offset, int shift, size_t bytes, auto&& fn) {
        const size_t src = ORIGIN + offset;
        const size_t dst = src + shift;

        ::memcpy(expected, pristine, sizeof(expected));
        ::memcpy(actual, pristine, sizeof(actual));
        ::memcpy(expected + dst, pristine + src, bytes);

        const bool good = fn(actual + dst, actual + src) == actual + dst &&
                          !::memcmp(expected, actual, sizeof(actual));

        if(!good)
            std::println("FAIL {} memmove n={} shift={} off={}", name, bytes, shift, offset);

        return good;
    };

    auto runtime = [&](const char* name, auto&& fn, std::initializer_list<size_t> offsets,
                       std::initializer_list<int> shifts, std::initializer_list<size_t> sizes) {
        bool ok = true;

        for(size_t n : sizes)
            for(int shift : shifts)
                for(size_t offset : offsets)
                    ok &= verify(name, offset, shift, n, [&](void* d, const void* s) { return fn(d, s, n); });

        return ok;
    };

    auto constant = [&]<size_t... Ns>(std::index_sequence<Ns...>) {
        bool ok = true;

        for(int shift : { -1100, -32, -4, -1, 0, 1, 4, 32, 1100 })
            for(size_t offset : { 0u, 1u, 2u, 4u })
                ((ok &= verify("constant", offset, shift, Ns,
                               [](void* d, const void* s) { return shz::memmove(d, s, Ns); })), ...);

        return ok;
    };

    auto typed = [&]<size_t... Ns>(std::index_sequence<Ns...>) {
        bool ok = true;

        for(int shift : { -1100, -16, -12, -8, -4, 0, 4, 8, 12, 16, 1100 })
            for(size_t offset : { 0u, 4u, 8u })
                ((ok &= verify("typed", offset, shift, Ns,
                               [](void* d, const void* s) {
                                   return static_cast<void*>(shz::memmove(static_cast<uint32_t*>(d),
                                                                          static_cast<const uint32_t*>(s), Ns));
                               })), ...);

        return ok;
    };

    auto bench = [&]<size_t Bytes, int Shift>(const char* name) {
        return (benchmark_cmp<void*>)(
            name, shz_memmove_,
            "memmove", [](void* d, const void* s, size_t n) { return ::memmove(d, s, n); },
            actual + ORIGIN + Shift, actual + ORIGIN, Bytes);
    };

    GBL_TEST_VERIFY(runtime("runtime", shz_memmove_,
                            { 0, 1, 2, 3, 4, 8, 17, 31 },
                            { -1100, -64, -39, -37, -33, -32, -31, -12, -8, -4, -3, -2, -1, 0,
                              1, 2, 3, 4, 8, 12, 31, 32, 33, 37, 39, 64, 1100 },
                            { 0, 1, 3, 4, 15, 16, 17, 19, 31, 33, 64, 95, 96, 97, 99, 127, 128, 135, 156, 187, 208, 255, 256, 257, 259, 287, 319,
                              1023, 1024, 1025, 1055, 1280 }));
    GBL_TEST_VERIFY(runtime("large", shz_memmove_,
                            { 0, 1, 2, 3, 4, 8, 17, 31 },
                            { -64, -33, -32, -8, -4, -2, -1, 1, 2, 3, 4, 8, 12, 31, 32, 33, 64 },
                            { 511, 512, 513, 2047, 2048, 2049, 2080, 2111 }));
    GBL_TEST_VERIFY(runtime("function", function,
                            { 0, 1, 2 }, { -1100, -37, -4, -2, -1, 0, 1, 2, 4, 37, 1100 },
                            { 0, 3, 16, 95, 255, 256, 1024, 1280 }));
    GBL_TEST_VERIFY(constant(std::index_sequence<0, 1, 3, 4, 8, 15, 16, 32, 33, 64, 96, 128, 256, 1024, 1280>{}));
    GBL_TEST_VERIFY(typed(std::index_sequence<4, 8, 12, 16, 20>{}));

    bench.template operator()<  64,    8>("shz::memmove backward     64");
    bench.template operator()<  64,   -8>("shz::memmove forward      64");
    bench.template operator()<1024, 1056>("shz::memmove apart      1024");
    bench.template operator()<1024,    8>("shz::memmove bwd 8-off  1024");
    bench.template operator()<1024,   -8>("shz::memmove fwd 8-off  1024");
    bench.template operator()<1024,    4>("shz::memmove bwd 4-off  1024");
    bench.template operator()<2304,    8>("shz::memmove bwd 8-off  2304");
    bench.template operator()<2304,    4>("shz::memmove bwd 4-off  2304");
    bench.template operator()<2304,    1>("shz::memmove bwd near   2304");
    bench.template operator()<2304,   33>("shz::memmove bwd 1/3-off 2304");
    bench.template operator()<1024,   -4>("shz::memmove fwd 4-off  1024");
    bench.template operator()<1024,    2>("shz::memmove bwd 2-off  1024");
    bench.template operator()<1024,   -2>("shz::memmove fwd 2-off  1024");
    bench.template operator()<1024,    1>("shz::memmove bwd near   1024");
    bench.template operator()<1024,   -1>("shz::memmove fwd near   1024");
    bench.template operator()<1024,   33>("shz::memmove bwd 1/3-off 1024");
    bench.template operator()<1024,  -33>("shz::memmove fwd 1/3-off 1024");
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy_fast)
#if !(SHZ_BACKEND == SHZ_SH4)
    GBL_TEST_SKIP("Skipping libfastmem test, SH4 only!");
#else
    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 8, 32, PADDING>)(memcpy_fast));
    GBL_TEST_VERIFY((memcpy_bench <BUFFER_SIZE, 8, 32, PADDING>)(memcpy_fast));
#endif
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy_sq_32)
    auto sq_memcpy = [](void* dst, const void* src, size_t bytes) {
#if SHZ_BACKEND == SHZ_SH4
        dcache_inval_range(reinterpret_cast<uintptr_t>(dst), bytes);
        auto* d = sq_lock(dst);
#else
        auto* d = dst;
#endif
        auto* ret = shz_sq_memcpy32(d, src, bytes);
#if SHZ_BACKEND == SHZ_SH4
        sq_unlock();
#endif
        return ret;
    };

    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 8, 32, PADDING>)(sq_memcpy));
    GBL_TEST_VERIFY((memcpy_bench <BUFFER_SIZE, 8, 32, PADDING>)(sq_memcpy));
#if SHZ_BACKEND == SHZ_SH4
    GBL_TEST_VERIFY((sq_fast_cpy_bench<BUFFER_SIZE, 8, 32, PADDING>)(sq_memcpy));
#endif
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy_sq_32_xmtrx)
    auto sq_memcpy = [](void* dst, const void* src, size_t bytes) {
#if SHZ_BACKEND == SHZ_SH4
        dcache_inval_range(reinterpret_cast<uintptr_t>(dst), bytes);
        auto* d = sq_lock(dst);
#else
        auto* d = dst;
#endif
        auto* ret = shz::sq_memcpy32_xmtrx(d, src, bytes);
#if SHZ_BACKEND == SHZ_SH4
        sq_unlock();
#endif
        return ret;
    };

    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 8, 32, PADDING>)(sq_memcpy));
    GBL_TEST_VERIFY((memcpy_bench <BUFFER_SIZE, 8, 32, PADDING>)(sq_memcpy));
#if SHZ_BACKEND == SHZ_SH4
    GBL_TEST_VERIFY((sq_fast_cpy_bench<BUFFER_SIZE, 8, 32, PADDING>)(sq_memcpy));
#endif
GBL_TEST_CASE_END

GBL_TEST_CASE(memset)
    constexpr size_t PAD_ = 64;
    alignas(32) uint8_t dstbuf[2 * PAD_ + 32 + 2051];
    struct alignas(8) a8 { uint8_t b[8]; };

    auto shz_memset_ = [](void* d, int v, size_t n) { return shz::memset(d, v, n); };
    void* (*volatile function)(void*, int, size_t) = shz_memset;

    auto verify = [&](const char* name, size_t offset, size_t bytes, int value, auto&& fn) {
        const uint8_t expected = static_cast<uint8_t>(value);
        const uint8_t poison   = static_cast<uint8_t>(~expected);
        uint8_t*      d        = dstbuf + PAD_ + offset;

        for(size_t i = 0; i < sizeof(dstbuf); ++i)
            dstbuf[i] = poison;

        bool good = fn(static_cast<void*>(d)) == d;

        for(size_t i = 0; i < sizeof(dstbuf); ++i)
            if(dstbuf[i] != ((i >= PAD_ + offset && i < PAD_ + offset + bytes)? expected : poison))
                good = false;

        if(!good)
            std::println("FAIL {} memset offset={} n={} value={}", name, offset, bytes, value);

        return good;
    };

    auto runtime = [&](auto&& fn, std::initializer_list<size_t> offsets, std::initializer_list<size_t> sizes) {
        bool ok = true;

        for(size_t offset : offsets)
            for(size_t n : sizes)
                for(int value : { 0, 0x5C, -1, 0x1AB })
                    ok &= verify("runtime", offset, n, value, [&](void* d) { return fn(d, value, n); });

        return ok;
    };

    auto constant = [&]<typename T, size_t Align, size_t... Ns>(std::index_sequence<Ns...>) {
        bool ok = true;

        auto one = [&]<size_t N>(size_t offset) {
            int value = 0x1AB;

            ok &= verify("constant", offset, N, value, [&](void* d) { return shz::memset(static_cast<T*>(d), value, N); });
            ok &= verify("constant", offset, N, 0,     [&](void* d) { return shz::memset(static_cast<T*>(d), 0, N); });
        };

        for(size_t offset = 0; offset < 32; offset += Align)
            (one.template operator()<Ns>(offset), ...);

        return ok;
    };

    using sizes_ = std::index_sequence<0, 1, 2, 3, 4, 5, 7, 8, 15, 16, 17, 31, 32, 33, 47, 63,
                                       64, 65, 94, 95, 96, 97, 127, 128, 191, 192, 256, 1027>;

    auto bench = [&]<size_t Bytes, size_t Offset>(const char* name, auto&& fn) {
        static_assert(Bytes + Offset <= sizeof(dstbuf));

        return (benchmark_cmp<void*>)(
            name, fn,
            "memset", [](void* d, int v, size_t n) { return ::memset(d, v, n); },
            dstbuf + Offset, 0x5C, Bytes);
    };

    GBL_TEST_VERIFY(runtime(shz_memset_,
                            { 0, 1, 2, 3, 4, 5, 6, 7, 8, 12, 16, 20, 24, 28, 31 },
                            { 0, 1, 2, 3, 4, 5, 7, 8, 11, 12, 13, 15, 16, 17, 31, 32, 33, 63, 64,
                              65, 95, 96, 100, 127, 128, 190, 191, 192, 193, 194, 195, 196, 197,
                              198, 199, 200, 223, 224, 255, 256, 257, 512, 1023, 2048, 2051 }));
    GBL_TEST_VERIFY(runtime(function, { 0, 1, 6, 8 }, { 0, 3, 11, 12, 64, 191, 192, 1023 }));

    GBL_TEST_VERIFY((constant.template operator()<void,     1>(sizes_{})));
    GBL_TEST_VERIFY((constant.template operator()<uint16_t, 2>(sizes_{})));
    GBL_TEST_VERIFY((constant.template operator()<uint32_t, 4>(sizes_{})));
    GBL_TEST_VERIFY((constant.template operator()<a8,       8>(sizes_{})));

    bench.template operator()<   8, 0>("shz::memset aligned         8", shz_memset_);
    bench.template operator()<  64, 0>("shz::memset aligned        64", shz_memset_);
    bench.template operator()<  64, 1>("shz::memset misaligned     64", shz_memset_);
    bench.template operator()<1024, 0>("shz::memset aligned      1024", shz_memset_);
    bench.template operator()<1024, 1>("shz::memset misaligned   1024", shz_memset_);
    bench.template operator()<  16, 0>("shz::memset const void*    16",
        [](void* d, int v, size_t) { return shz::memset(d, v, 16); });
    bench.template operator()<  64, 0>("shz::memset const void*    64",
        [](void* d, int v, size_t) { return shz::memset(d, v, 64); });
    bench.template operator()<  32, 0>("shz::memset const u16*     32",
        [](void* d, int v, size_t) { return shz::memset(static_cast<uint16_t*>(d), v, 32); });
    bench.template operator()<  64, 0>("shz::memset const u32*     64",
        [](void* d, int v, size_t) { return shz::memset(static_cast<uint32_t*>(d), v, 64); });
    bench.template operator()< 256, 0>("shz::memset const void*   256",
        [](void* d, int v, size_t) { return shz::memset(d, v, 256); });
GBL_TEST_CASE_END

GBL_TEST_CASE(memset8)
    static MemcpyBuffer<BUFFER_SIZE + 32, 32, PADDING> dst;
    constexpr uint64_t value = 0x0123456789abcdefull;

    for(size_t offset : { size_t(0), size_t(8), size_t(24) }) {
        for(size_t bytes : { size_t(0), size_t(8), size_t(24), size_t(64), size_t(72), size_t(BUFFER_SIZE) }) {
            for(auto& c : dst.prepad ) c = 0;
            for(auto& c : dst.buffer ) c = 0xaa;
            for(auto& c : dst.postpad) c = 0;

            uint8_t* d = dst.buffer.data() + offset;

            GBL_TEST_VERIFY(shz::memset8(d, value, bytes) == d);

            for(auto c : dst.prepad)
                GBL_TEST_VERIFY(!c);
            for(auto c : dst.postpad)
                GBL_TEST_VERIFY(!c);
            for(size_t b = 0; b < offset; ++b)
                GBL_TEST_VERIFY(dst.buffer[b] == 0xaa);
            for(size_t b = 0; b < bytes; b += sizeof(uint64_t)) {
                uint64_t word;
                memcpy(&word, &d[b], sizeof(word));
                GBL_TEST_VERIFY(word == value);
            }
            for(size_t b = offset + bytes; b < dst.buffer.size(); ++b)
                GBL_TEST_VERIFY(dst.buffer[b] == 0xaa);
        }
    }

    (benchmark_cmp<void*>)(
        "shz::memset8",
        [](void* d, uint64_t v, size_t n) { return shz::memset8(d, v, n); },
        "uint64_t loop",
        [](void* d, uint64_t v, size_t n) {
            auto* w = static_cast<uint64_t*>(d);
            for(size_t i = 0; i < n / sizeof(uint64_t); ++i)
                w[i] = v;
            return d;
        },
        dst.buffer.data(), value, size_t(BUFFER_SIZE));
GBL_TEST_CASE_END

GBL_TEST_REGISTER(memcpy1,
                  memcpy2,
                  memcpy4,
                  memcpy8,
                  memcpy32,
                  memcpy64,
                  memcpy128,
                  memcpy,
                  memmove,
                  memcpy_fast,
                  memcpy_sq_32,
                  memcpy_sq_32_xmtrx,
                  memset,
                  memset8)