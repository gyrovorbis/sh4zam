#include <sys/cdefs.h>
#include <stddef.h>
#include <fastmem/fastmem.h>

#define SHZ_MEMCPY_LZ4_NAME                     fast
#define SHZ_MEMCPY_LZ4_MEMCPY(dst, src, size)   memcpy_fast(dst, src, size)
#include "shz_memcpy_lz4.inc.c"
