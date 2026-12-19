#include "shz_memcpy_plot.hpp"

void memcpy_plot::run_lz4() {
    static constexpr const char* words[] = {
        "vector", "matrix", "quaternion", "transform", "dreamcast", "fsrra", "fipr", "ftrv",
        "xmtrx", "memcpy", "store", "queue", "cache", "line", "prefetch", "the", "of", "and",
        "to", "a", "in", "is", "for", "with", "vertex", "texture", "polygon", "frame"
    };

    uint32_t seed = 0x5eed1234u;
    auto next = [&] { return seed = seed * 1664525u + 1013904223u; };

    for(size_t i = 0; i < LZ4_BYTES;) {
        const uint32_t r = next();
        char           token[16];
        int            len;

        if(!(r & 0x7))
            len = snprintf(token, sizeof(token), "%u ", unsigned(r >> 16));
        else if((r & 0x3f) == 0x3f)
            len = snprintf(token, sizeof(token), "\n");
        else
            len = snprintf(token, sizeof(token), "%s ", words[(r >> 8) % std::size(words)]);

        const size_t n = std::min(size_t(len), LZ4_BYTES - i);
        ::memcpy(lz4_src + i, token, n);
        i += n;
    }

    auto lz4 = [&](const char* func, auto compress, auto decompress) {
        memset(lz4_cmp, 0, sizeof(lz4_cmp));
        memset(lz4_dst, 0, sizeof(lz4_dst));

        const int csize = compress(lz4_src, lz4_cmp, int(LZ4_BYTES), int(LZ4_BOUND));
        const int dsize = csize > 0? decompress(lz4_cmp, lz4_dst, csize, int(LZ4_BYTES)) : -1;

        if((dsize != int(LZ4_BYTES) || ::memcmp(lz4_src, lz4_dst, LZ4_BYTES)) && ++failCount <= 8)
            std::println("FAIL {} lz4 round trip: {} -> {} -> {} bytes", func, LZ4_BYTES, csize, dsize);

        std::println("\tmemcpy_plot: lz4 {} {} -> {} bytes ({:.2f}:1)",
                     func, LZ4_BYTES, csize, double(LZ4_BYTES) / csize);

        const auto [cu, cc] = measure(compress, static_cast<const char*>(lz4_src), static_cast<char*>(lz4_cmp),
                                      int(LZ4_BYTES), int(LZ4_BOUND));
        csv += std::format("lz4,{},compress,32,32,{},{},{},{}\n", func, LZ4_BYTES, cu, cc, unit);

        const auto [du, dc] = measure(decompress, static_cast<const char*>(lz4_cmp), static_cast<char*>(lz4_dst),
                                      csize, int(LZ4_BYTES));
        csv += std::format("lz4,{},decompress,32,32,{},{},{},{}\n", func, LZ4_BYTES, du, dc, unit);

        rows += 2;
    };

    lz4("shz_memcpy", shz_lz4_compress_shz,  shz_lz4_decompress_shz);
    lz4("memcpy",     shz_lz4_compress_libc, shz_lz4_decompress_libc);
#if SHZ_BACKEND == SHZ_SH4
    lz4("memcpy_fast", shz_lz4_compress_fast, shz_lz4_decompress_fast);
#endif
}
