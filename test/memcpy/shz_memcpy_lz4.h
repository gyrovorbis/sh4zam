#ifndef SHZ_MEMCPY_LZ4_H
#define SHZ_MEMCPY_LZ4_H

#ifdef __cplusplus
extern "C" {
#endif

#define SHZ_MEMCPY_LZ4_DECLARE(name) \
    int shz_lz4_compress_##name(const char* src, char* dst, int srcSize, int dstCapacity); \
    int shz_lz4_decompress_##name(const char* src, char* dst, int compressedSize, int dstCapacity);

SHZ_MEMCPY_LZ4_DECLARE(shz)
SHZ_MEMCPY_LZ4_DECLARE(libc)
SHZ_MEMCPY_LZ4_DECLARE(fast)

#ifdef __cplusplus
}
#endif

#endif
