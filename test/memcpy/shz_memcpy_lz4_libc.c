#define SHZ_MEMCPY_LZ4_NAME                     libc
#define SHZ_MEMCPY_LZ4_MEMCPY(dst, src, size)   memcpy(dst, src, size)
#include "shz_memcpy_lz4.inc.c"
