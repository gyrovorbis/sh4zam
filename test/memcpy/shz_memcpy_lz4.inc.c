#include "shz_memcpy_lz4.h"
#include "sh4zam/shz_mem.h"

#include <string.h>

#define SHZ_MEMCPY_LZ4_CAT_(a, b) a##b
#define SHZ_MEMCPY_LZ4_CAT(a, b)  SHZ_MEMCPY_LZ4_CAT_(a, b)
#define SHZ_MEMCPY_LZ4_NAMED(sym) SHZ_MEMCPY_LZ4_CAT(sym##_, SHZ_MEMCPY_LZ4_NAME)

#define LZ4LIB_VISIBILITY            static
#define LZ4_PUBLISH_STATIC_FUNCTIONS
#define LZ4_memcpy(dst, src, size)   SHZ_MEMCPY_LZ4_MEMCPY(dst, src, size)

#define LZ4_compress_forceExtDict                 SHZ_MEMCPY_LZ4_NAMED(LZ4_compress_forceExtDict)
#define LZ4_decompress_safe_forceExtDict          SHZ_MEMCPY_LZ4_NAMED(LZ4_decompress_safe_forceExtDict)
#define LZ4_decompress_safe_partial_forceExtDict  SHZ_MEMCPY_LZ4_NAMED(LZ4_decompress_safe_partial_forceExtDict)
#define LZ4_compress_destSize_extState            SHZ_MEMCPY_LZ4_NAMED(LZ4_compress_destSize_extState)
#define LZ4_loadDict_internal                     SHZ_MEMCPY_LZ4_NAMED(LZ4_loadDict_internal)

#ifdef __GNUC__
#   pragma GCC diagnostic push
#   pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "lz4.c"
#ifdef __GNUC__
#   pragma GCC diagnostic pop
#endif

static LZ4_stream_t shz_memcpy_lz4_state;

int SHZ_MEMCPY_LZ4_CAT(shz_lz4_compress_, SHZ_MEMCPY_LZ4_NAME)(const char* src, char* dst, int srcSize, int dstCapacity) {
    return LZ4_compress_fast_extState(&shz_memcpy_lz4_state, src, dst, srcSize, dstCapacity, 1);
}

int SHZ_MEMCPY_LZ4_CAT(shz_lz4_decompress_, SHZ_MEMCPY_LZ4_NAME)(const char* src, char* dst, int compressedSize, int dstCapacity) {
    return LZ4_decompress_safe(src, dst, compressedSize, dstCapacity);
}
