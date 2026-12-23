#include <string.h>
#include <wchar.h>
#ifdef __cplusplus
#   include <cstring>
#   include <cwchar>
#   include <string>
#   include <vector>
#   include "sh4zam/shz_sh4zam.hpp"
#else
#   include "sh4zam/shz_sh4zam.h"
#endif

#define memcpy(dst, src, bytes)  shz_memcpy(dst, src, bytes)
#define memmove(dst, src, bytes) shz_memmove(dst, src, bytes)
#define memset(dst, val, bytes)  shz_memset(dst, val, bytes)

void* shz_mem_override_check(void* dst, const void* src, size_t bytes) {
    memcpy(dst, src, bytes);
    memmove(dst, src, bytes);
#ifdef __cplusplus
    (shz::memcpy)(dst, src, bytes);
    (shz::memmove)(dst, src, bytes);
    (shz::memset)(dst, 0, bytes);
#endif
    return memset(dst, 0, bytes);
}
