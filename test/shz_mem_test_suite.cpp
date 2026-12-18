#include "shz_test_scenario.h"
#include "shz_test.hpp"
#include "sh4zam/shz_mem.hpp"
#include "shz_memcpy_plot.hpp"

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

template<size_t Bytes, size_t SrcOff, size_t DstOff, size_t Pad>
bool memcpy_offset_bench(const char* name) {
    static MemcpyBuffer<Bytes + 32, 32, Pad> src;
    static MemcpyBuffer<Bytes + 32, 32, Pad> dst;

    return (benchmark_cmp<void*>)(
        name,
        [](void* d, const void* s, size_t n) { return shz::memcpy(d, s, n); },
        "memcpy",
        [](void* d, const void* s, size_t n) { return ::memcpy(d, s, n); },
        dst.buffer.data() + DstOff, src.buffer.data() + SrcOff, Bytes);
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
    auto shz_memcpy_ = [](void* d, const void* s, size_t n) { return shz::memcpy(d, s, n); };

    auto typed = []<typename D, typename S, size_t... Ns>(std::index_sequence<Ns...>) {
        alignas(32) static uint8_t srcbuf[256];
        alignas(32) static uint8_t dstbuf[256];
        bool ok = true;

        gblRandBuffer(srcbuf, sizeof(srcbuf));

        auto one = [&]<size_t N>(size_t soff, size_t doff) {
            memset(dstbuf, 0xAA, sizeof(dstbuf));
            shz::memcpy(reinterpret_cast<D*>(dstbuf + 32 + doff),
                        reinterpret_cast<const S*>(srcbuf + 32 + soff), N);

            bool good = !::memcmp(dstbuf + 32 + doff, srcbuf + 32 + soff, N);
            for(size_t i = 0; i < sizeof(dstbuf); ++i)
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
                                       31, 32, 33, 63, 64, 65, 66, 100, 128, 129, 130>;

    GBL_TEST_VERIFY((typed.template operator()<float,    uint16_t>(sizes_{})));
    GBL_TEST_VERIFY((typed.template operator()<uint16_t, float   >(sizes_{})));
    GBL_TEST_VERIFY((typed.template operator()<float,    uint8_t >(sizes_{})));
    GBL_TEST_VERIFY((typed.template operator()<uint8_t,  float   >(sizes_{})));
    GBL_TEST_VERIFY((typed.template operator()<uint16_t, uint16_t>(sizes_{})));
    GBL_TEST_VERIFY((typed.template operator()<uint32_t, uint32_t>(sizes_{})));
    GBL_TEST_VERIFY((typed.template operator()<bool,     bool    >(sizes_{})));

    GBL_TEST_VERIFY((memcpy_verify<BUFFER_SIZE, 8, 32, PADDING>)(shz_memcpy_));
    GBL_TEST_VERIFY((memcpy_bench <BUFFER_SIZE, 8, 32, PADDING>)(shz_memcpy_));
GBL_TEST_CASE_END

GBL_TEST_CASE(memmove)
    alignas(32) static uint8_t expected[4096];
    alignas(32) static uint8_t actual[4096];
    bool ok = true;

    for(size_t n : { 0u, 1u, 3u, 16u, 31u, 33u, 127u, 128u, 255u, 1024u })
        for(int shift : { -37, -8, -2, -1, 0, 1, 2, 8, 37, 1100 })
            for(size_t off : { 0u, 1u, 2u, 4u }) {
                const size_t src = 1536 + off;
                const size_t dst = src + shift;

                gblRandBuffer(expected, sizeof(expected));
                ::memcpy(actual, expected, sizeof(actual));

                ::memmove(expected + dst, expected + src, n);
                shz::memmove(actual + dst, actual + src, n);

                if(::memcmp(expected, actual, sizeof(actual))) {
                    std::println("FAIL memmove n={} shift={} off={}", n, shift, off);
                    ok = false;
                }
            }

    GBL_TEST_VERIFY(ok);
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

bool memcpy_profile_(unsigned soff, unsigned doff) {
    constexpr unsigned MAX_ = 512;
    constexpr unsigned PAD_ = 64;

    alignas(32) static uint8_t srcbuf[MAX_ + 2 * PAD_];
    alignas(32) static uint8_t dstbuf[MAX_ + 2 * PAD_];
    alignas(32) static uint8_t refbuf[MAX_ + 2 * PAD_];
    static benchmark_cmp_result results[MAX_ + 1];

    static constexpr const char* gainzNames[] = {
        "EQUAL", "GAINZ", "APPROX", "SKETCH", "LOSSEZ"
    };

    unsigned failCount   = 0;
    unsigned verdicts[5] = {};

    for(unsigned n = 1; n <= MAX_; ++n) {
        gblRandBuffer(srcbuf, sizeof(srcbuf));
        memset(dstbuf, 0xAA, sizeof(dstbuf));
        memset(refbuf, 0xAA, sizeof(refbuf));

        shz::memcpy(dstbuf + PAD_ + doff, srcbuf + PAD_ + soff, n);
        ::memcpy(refbuf + PAD_ + doff, srcbuf + PAD_ + soff, n);

        if(::memcmp(dstbuf, refbuf, sizeof(dstbuf))) {
            ++failCount;
            if(failCount <= 8)
                std::println("FAIL soff={} doff={} n={}", soff, doff, n);
        }
    }

    for(unsigned n = 1; n <= MAX_; ++n) {
        (benchmark_cmp<void*, true>)(
            "shz::memcpy",
            [](void* d, const void* s, size_t c) { return shz::memcpy(d, s, c); },
            "memcpy",
            [](void* d, const void* s, size_t c) { return ::memcpy(d, s, c); },
            dstbuf + PAD_ + doff, srcbuf + PAD_ + soff, static_cast<size_t>(n));

        results[n] = benchmark_cmp_last;
        ++verdicts[results[n].gainz];
    }

    std::println("\n\tsrc+{} dst+{}", soff, doff);
    std::println("\t{:>5} | {:>8} {:>8} {:>7} | {:>8} {:>8} {:>7} | {}",
                 "bytes", "shz unc", "ref unc", "x unc", "shz cch", "ref cch", "x cch", "verdict");
    std::println("\t{:-<5}-+-{:-<8}-{:-<8}-{:-<7}-+-{:-<8}-{:-<8}-{:-<7}-+-{:-<7}",
                 "", "", "", "", "", "", "", "");

    for(unsigned n = 1; n <= MAX_; ++n) {
        const auto& r = results[n];
        std::println("\t{:5} | {:8} {:8} {:7.3f} | {:8} {:8} {:7.3f} | {}",
                     n, r.shzUncached, r.refUncached, r.uncachedGainz,
                     r.shzCached, r.refCached, r.cachedGainz, gainzNames[r.gainz]);
    }

    std::println("\n\tsrc+{} dst+{}: {} GAINZ, {} EQUAL, {} APPROX, {} SKETCH, {} LOSSEZ\n",
                 soff, doff,
                 verdicts[SHZ_BENCHMARK_GAINZ], verdicts[SHZ_BENCHMARK_EQUAL],
                 verdicts[SHZ_BENCHMARK_APPROX], verdicts[SHZ_BENCHMARK_SKETCH],
                 verdicts[SHZ_BENCHMARK_LOSSEZ]);

    return !failCount;
}

GBL_TEST_CASE(memcpy_profile)
    GBL_TEST_SKIP("Temporarily disabled.");
    GBL_TEST_VERIFY(memcpy_profile_(0,  0));
    GBL_TEST_VERIFY(memcpy_profile_(8,  16));
    GBL_TEST_VERIFY(memcpy_profile_(4,  0));
    GBL_TEST_VERIFY(memcpy_profile_(3,  17));
    GBL_TEST_VERIFY(memcpy_profile_(1,  0));
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy_alignment_sweep)
    alignas(32) static uint8_t srcbuf[512];
    alignas(32) static uint8_t dstbuf[512];
    alignas(32) static uint8_t refbuf[512];

    for(unsigned i = 0; i < sizeof(srcbuf); ++i)
        srcbuf[i] = static_cast<uint8_t>(i * 7u + 3u);

    unsigned failCount = 0;

    for(unsigned soff = 0; soff <= 8; ++soff)
        for(unsigned doff = 0; doff <= 8; ++doff)
            for(unsigned n = 1; n <= 300; ++n) {
                memset(dstbuf, 0xAA, sizeof(dstbuf));
                memset(refbuf, 0xAA, sizeof(refbuf));

                shz::memcpy(dstbuf + doff, srcbuf + soff, n);
                ::memcpy(refbuf + doff, srcbuf + soff, n);

                if(::memcmp(dstbuf, refbuf, sizeof(dstbuf))) {
                    ++failCount;
                    if(failCount <= 8) {
                        unsigned bad = 0;
                        while(bad < sizeof(dstbuf) && dstbuf[bad] == refbuf[bad])
                            ++bad;
                        std::println("FAIL soff={} doff={} n={:3}: first bad byte {}, "
                                     "got {:#x} want {:#x}",
                                     soff, doff, n, bad, dstbuf[bad], refbuf[bad]);
                    }
                }
            }

    GBL_TEST_VERIFY(!failCount);

    (memcpy_offset_bench<256, 0, 0, PADDING>)("shz::memcpy s+0 d+0");
    (memcpy_offset_bench<256, 0, 4, PADDING>)("shz::memcpy s+0 d+4");
    (memcpy_offset_bench<256, 4, 0, PADDING>)("shz::memcpy s+4 d+0");
    (memcpy_offset_bench<256, 1, 0, PADDING>)("shz::memcpy s+1 d+0");
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy_alignment_sweep_full)
    constexpr unsigned PAD_ = 64;

    alignas(32) static uint8_t srcbuf[1024];
    alignas(32) static uint8_t dstbuf[1024];
    alignas(32) static uint8_t refbuf[1024];

    static constexpr unsigned sizes[] = {
        0,   1,   2,   3,   4,   5,   7,   8,   9,  15,  16,  17,
       31,  32,  33,  39,  63,  64,  65,  95, 127, 128, 129, 159,
      160, 255, 256, 257, 287, 288, 383, 384, 512
    };

    for(unsigned i = 0; i < sizeof(srcbuf); ++i)
        srcbuf[i] = static_cast<uint8_t>(i * 31u + 17u);

    unsigned failCount = 0;

    for(unsigned soff = 0; soff < 32; ++soff)
        for(unsigned doff = 0; doff < 32; ++doff)
            for(unsigned n : sizes) {
                memset(dstbuf, 0xAA, sizeof(dstbuf));
                memset(refbuf, 0xAA, sizeof(refbuf));

                shz::memcpy(dstbuf + PAD_ + doff, srcbuf + PAD_ + soff, n);
                ::memcpy(refbuf + PAD_ + doff, srcbuf + PAD_ + soff, n);

                if(::memcmp(dstbuf, refbuf, sizeof(dstbuf))) {
                    ++failCount;
                    if(failCount <= 8) {
                        unsigned bad = 0;
                        while(bad < sizeof(dstbuf) && dstbuf[bad] == refbuf[bad])
                            ++bad;
                        std::println("FAIL soff={} doff={} n={:3}: first bad byte {}, "
                                     "got {:#x} want {:#x}",
                                     soff, doff, n, bad, dstbuf[bad], refbuf[bad]);
                    }
                }
            }

    GBL_TEST_VERIFY(!failCount);

    (memcpy_offset_bench<512,  0,  0, PADDING>)("shz::memcpy s+0  d+0 ");
    (memcpy_offset_bench<512,  0, 24, PADDING>)("shz::memcpy s+0  d+24");
    (memcpy_offset_bench<512,  8, 16, PADDING>)("shz::memcpy s+8  d+16");
    (memcpy_offset_bench<512,  3, 17, PADDING>)("shz::memcpy s+3  d+17");
GBL_TEST_CASE_END

GBL_TEST_CASE(memcpy_plot)
    GBL_TEST_VERIFY(memcpy_plot{}.run());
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
                  memcpy_profile,
                  memcpy_alignment_sweep,
                  memcpy_alignment_sweep_full,
                  memcpy_plot,
                  memset8)