/*! \file
 *  \brief   Memory API
 *  \ingroup memory
 *
 *  API built around copying, assigning, and working with memory, providing
 *  drop-in replacements for standard C's memcpy(), memset(), and memmove()
 *  routines along with hand-optimized special-purpose routines.
 *
 * \author 2025, 2026 Falco Girgis
 * \author 2020 MoopTheHedgehog
 *
 * \copyright MIT License
 *
 * \important Do not copy this file or its routines into other projects. Use the
 *            KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */

#ifndef SHZ_MEM_H
#define SHZ_MEM_H

#include "shz_cdefs.h"

#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
#   include <cstring>
#endif

/*! \defgroup memory Memory
    \brief    Routines for managing memory.

    This API provides the following types of memory routines:
        - special instruction intrinsics
        - cache operations
        - memcpy()-type routines

    \warning
    memcpy()-like routines will typically always check for
    proper alignment and size increments of parameters using
    assert(), so make sure to build a release build (-DNDEBUG)
    for maximal gainz, when not debugging.

    \note
    On the Dreamcast, you can replace the C library's slow memcpy(), memset(),
    and memmove() across your entire program, including within KallistiOS and
    any other libraries, by adding this to your linker flags:

        -Wl,--defsym=_memcpy=_shz_memcpy,--defsym=_memset=_shz_memset,--defsym=_memmove=_shz_memmove

    Only do this with the SH4 back-end: the SW back-end is implemented with the
    C library's routines, so they would end up calling themselves forever.
    Calling shz_memcpy(), shz_memset(), and shz_memmove() directly is still the
    fastest option for hot code, since they can be inlined.

    To have calls to memcpy(), memset(), and memmove() in your own code inlined
    as well, you can define them as macros forwarding onto SH4ZAM, after
    all of your other includes:

        #define memcpy(dst, src, bytes)  shz_memcpy(dst, src, bytes)
        #define memmove(dst, src, bytes) shz_memmove(dst, src, bytes)
        #define memset(dst, val, bytes)  shz_memset(dst, val, bytes)

    Headers included after the macros can fail to compile, since some C and
    C++ standard library headers declare or call these functions by name.
    The macros only reach calls written by name in the code you compile with
    them. Function pointers, other libraries, and the copies the compiler emits
    for struct assignment still go through the linker symbols above. In C++,
    qualified calls such as std::memcpy() no longer compile with these macros
    defined; parenthesize the name, as in (std::memcpy)(), to call the C
    library instead.
 */

/*! \def    SHZ_MEMCPY_SMALL
    \brief  Optimizes shz_memcpy() for size, rather than performance.

    Defaults to 1 when compiling for size (`-Os` or `-Oz`) and to 0 otherwise.
    When it is 1, the SH4 back-end moves its inline handling of misaligned,
    runtime-sized copies of 32 bytes or less out of line, into
    the same routine that already handles larger misaligned copies.

    This removes about 24 instructions from every runtime-sized shz_memcpy()
    call site whose pointer types aren't proven 4-byte aligned. Misaligned
    copies of 1 to 32 bytes become roughly 30-50% slower. Aligned copies and
    constant-sized copies are unaffected.

    It only affects translation units compiled with it, so only define it for
    translation units in the cold paths, which you'd typically use `-Os` with.

    \sa shz_memcpy()
*/
#ifndef SHZ_MEMCPY_SMALL
#   ifndef __OPTIMIZE_SIZE__
#       define SHZ_MEMCPY_SMALL 0
#   else
#       define SHZ_MEMCPY_SMALL 1
#   endif
#endif

/*! \def    SHZ_MEMSET_SMALL
    \brief  Optimizes shz_memset() for size, rather than performance.

    Defaults to 1 when compiling for size (`-Os` or `-Oz`) and to 0 otherwise.
    When it is 1, the SH4 back-end replaces its inline handling of
    runtime-sized fills with a call to a single shared routine. The same goes
    for constant-sized fills of 65 to 95 bytes, or of 33 to 95 bytes when the
    pointer type isn't proven 4-byte aligned. Other constant-sized fills are
    unaffected.

    This removes about 38 to 68 instructions from every runtime-sized
    shz_memset() call site, leaving only the function call. Runtime-sized fills
    of 1 to 16 bytes become roughly 15-65% slower, with the difference shrinking
    as the size grows. Those through pointer types proven 4-byte aligned become
    roughly 35-65% slower up to 64 bytes.

    It only affects translation units compiled with it, so only define it for
    translation units in the cold paths, which you'd typically use `-Os` with.

    \sa shz_memset()
*/
#ifndef SHZ_MEMSET_SMALL
#   ifndef __OPTIMIZE_SIZE__
#       define SHZ_MEMSET_SMALL 0
#   else
#       define SHZ_MEMSET_SMALL 1
#   endif
#endif

/*! \def    SHZ_MEMMOVE_SMALL
    \brief  Optimizes shz_memmove() for size, rather than performance.

    Defaults to 1 when compiling for size (`-Os` or `-Oz`) and to 0 otherwise.
    When it is 1, the SH4 back-end replaces its inline handling of
    constant-sized moves with a call to the same routine that already handles
    runtime-sized moves. Runtime-sized moves are unaffected.

    It only affects translation units compiled with it, so only define it for
    translation units in the cold paths, which you'd typically use `-Os` with.

    \sa shz_memmove()
*/
#ifndef SHZ_MEMMOVE_SMALL
#   ifndef __OPTIMIZE_SIZE__
#       define SHZ_MEMMOVE_SMALL 0
#   else
#       define SHZ_MEMMOVE_SMALL 1
#   endif
#endif

 //! Used to prepopulate the cache line mapping to the given address, before it is used.
 #define SHZ_PREFETCH(ptr)  SHZ_PREFETCH_(ptr)

SHZ_DECLS_BEGIN

/*! \name  C stdlib Replacements
    \brief Routine replacing the C standard library copy/set API.
    @{
*/

/*! Generic, drop-in faster memcpy() replacement.

    Copies \p bytes from \p src to \p dst, determining the most efficient
    specialization to call into at run-time, returning \p dst.

    There are no alignment or size requirements for this routine, but it is
    specifically optimized for 2-, 4-, 8-, and 32-byte alignments, with
    bigger alignments bringing bigger gainz, with 8-byte aligned sources
    and 32-byte aligned destinations being the maximum for performance.

    \note
    This is implemented as a macro so that certain back-ends may opt to forward
    it directly to the compiler, allowing it to emit its own builtin calls. You
    should always call shz_memcpy() through the macro, whenever possible, but
    should you need an actual function call or function pointer, you can escape
    the macro and call directly into the function by using parenthesis:

        (shz_memcpy)(dst, src, bytes);

    \warning
    \p dst and \p src buffers should not be overlapping.

    \param  dst         Destination buffer to copy into.
    \param  src         Source buffer to copy from.
    \param  bytes       Total number of bytes to copy.

    \returns            \p dst buffer pointer.

    \sa shz_memcpy1(), shz_memcpy2(), shz_memcpy4(), shz_memcpy8(), shz_memcpy32(),
    shz_memcpy64(), shz_memcpy128()
*/
 #define shz_memcpy(dst, src, bytes)    shz_memcpy_(dst, src, bytes)

 /*! Generic, drop-in faster memset() replacement.

    Fills the given number of \p bytes in the \p dst buffer with the given
    \p value.

    There are no alignment or size requirements for \p dst; however, it is
    able to fill the buffer faster and faster for large fills as alignment
    increases, from 2-, 4-, 8-, and 32-byte alignments, with bigger
    alignments yielding bigger gainz.

    \note
    This is implemented as a macro so that certain back-ends may opt to forward
    it directly to the compiler, allowing it to emit its own builtin calls. You
    should always call shz_memset() through the macro, whenever possible, but
    should you need an actual function call or function pointer, you can escape
    the macro and call directly into the function by using parenthesis:

        (shz_memset)(dst, value, bytes);

    \param  dst     Destination buffer to fill.
    \param  value   Byte value to fill the buffer with.
    \param  bytes   Total number of bytes to fill buffer with.

    \returns        \p dst buffer pointer.

    \sa shz_memset8()
 */
#define shz_memset(dst, value, bytes)   shz_memset_(dst, value, bytes)


/*! Generic drop-in fast memmove() replacement.

    Copies \p bytes from \p src to \p dst, determining the most efficient
    specialization to call into at run-time, return \p dst. The source and
    destination buffers are allowed to overlap, making this routine slightly
    less efficient, but more versatile than shz_memcpy().

    There is no alignment or size requirement for this routine.

    \note
    This is implemented as a macro so that certain back-ends may opt to forward
    it directly to the compiler, allowing it to emit its own builtin calls. You
    should always call shz_memmove() through the macro, whenever possible, but
    should you need an actual function call or function pointer, you can escape
    the macro and call directly into the function by using parenthesis:

        (shz_memmove)(dst, src, bytes);

    \param  dst         Destination buffer to copy into.
    \param  src         Source buffer to copy from.
    \param  bytes       Total number of bytes to copy.

    \returns            \p dst buffer pointer.

    \sa shz_memcpy()
*/
#define shz_memmove(dst, src, bytes)    shz_memmove_(dst, src, bytes)

//! @}

/*! \name  Specializations
    \brief Specialized routines for specific sizes + alignments.
    @{
*/

/*! Copies an unaligned buffer to another one byte at a time.

    The \p dst pointer is returned.

    \note
    Typically, unless you know you are copying a tiny number of
    definitely unaligned bytes, you want to use shz_memcpy(),
    which automatically handles arbitrary alignment for you,
    potentially more efficiently than copying byte-by-byte.

    \warning
    \p dst and \p src buffers should not be overlapping.

    \sa shz_memcpy()
*/
SHZ_ACCESS(write_only, 1, 3) SHZ_ACCESS(read_only, 2, 3)
SHZ_INLINE void* shz_memcpy1(      void* SHZ_RESTRICT dst,
                             const void* SHZ_RESTRICT src,
                                  size_t              bytes) SHZ_NOEXCEPT;

/*! Copies from one 2-byte aligned buffer to another two bytes at a time.

    The \p dst pointer is returned.

    \warning
    \p dst and \p src must both be aligned by at least 2 bytes, and \p bytes
    must be a multiple of 2.

    \warning
    \p dst and \p src buffers should not be overlapping.
*/
SHZ_ACCESS(write_only, 1, 3) SHZ_ACCESS(read_only, 2, 3)
SHZ_INLINE void* shz_memcpy2(      void* SHZ_RESTRICT dst,
                             const void* SHZ_RESTRICT src,
                                  size_t              bytes) SHZ_NOEXCEPT;

/*! Copies a from one 4-byte aligned buffer to another 4 bytes at a time.

    The \p dst buffer is returned.

    \warning
    \p dst and \p src must both be aligned by at least 4 bytes, and
    \p bytes must be a multiple of 4.

    \warning
    \p dst and \p src buffers should not be overlapping.
*/
SHZ_ACCESS(write_only, 1, 3) SHZ_ACCESS(read_only, 2, 3)
SHZ_INLINE void* shz_memcpy4(      void* SHZ_RESTRICT dst,
                             const void* SHZ_RESTRICT src,
                                  size_t              bytes) SHZ_NOEXCEPT;

/*! Copies a from one 8-byte aligned buffer to another 8 bytes at a time.

    The \p dst buffer is returned.

    \warning
    \p dst and \p src must both be aligned by at least 8 bytes, and
    \p bytes must be a multiple of 8.

    \warning
    \p src and \p dst should not overlap.
*/
SHZ_ACCESS(write_only, 1, 3) SHZ_ACCESS(read_only, 2, 3)
SHZ_INLINE void* shz_memcpy8(      void* SHZ_RESTRICT dst,
                             const void* SHZ_RESTRICT src,
                                  size_t              bytes) SHZ_NOEXCEPT;

/*! Assigns the given 8-byte \p value to the \p bytes in \p dst.

    \warning
    \p dst should be at least 8-byte aligned, and \p bytes should be
    a multiple of 8!
*/
SHZ_ACCESS(write_only, 1, 3)
SHZ_INLINE void* shz_memset8(void* dst, uint64_t value, size_t bytes) SHZ_NOEXCEPT;

/*! Copies \p bytes from the \p src to the \p dst buffer in 32-byte chunks.

    Transfers from 8-byte aligned buffer, \p src to 32-byte aligned buffer, \p dst,
    32 bytes at a time. Returns the \p dst address.

    \warning
    \p dst must be 32-byte aligned, while \p src can be only 8-byte aligned. \p bytes must
    be a multiple of 32.

    \warning
    \p src and \p dst buffers must not overlap.

    \note
    This is the quickest way to move 32-byte chunks of data around *within memory*, but
    the shz_sq_memcpy32() will be faster when writing through the cache to external memory.

    \sa shz_sq_memcpy32()
*/
SHZ_ACCESS(write_only, 1, 3) SHZ_ACCESS(read_only, 2, 3)
SHZ_INLINE void* shz_memcpy32(      void* SHZ_RESTRICT dst,
                              const void* SHZ_RESTRICT src,
                                   size_t              bytes) SHZ_NOEXCEPT;

/*! Copies \p bytes from \p src to \p dst in 32-byte chunks, using the Store Queues.

    Transfers from 8-byte aligned buffer, \p src to 4-byte aligned address, \p dst,
    32 bytes at a time, writing through the cache, using the SH4's Store Queues.
    Returns the \p dst address.

    \warning
    \p src must be at least 8-byte aligned, while \p dst can be only 4-byte aligned.
    \p bytes must be a multiple of 32.

    \note
    This is the quickest way to move 32-byte chunks of data to *external memory*.
    When copying to cached memory, you must invalidate the cache lines containing
    \p dst before initiating the copy... Which means this routine becomes slower
    than doing memory-to-memory copies with shz_memcpy32().

    \sa shz_memcpy32(), shz_sq_memcpy32_1()
*/
SHZ_ACCESS(write_only, 1, 3) SHZ_ACCESS(read_only, 2, 3)
SHZ_INLINE void* shz_sq_memcpy32(      void* SHZ_RESTRICT dst,
                                 const void* SHZ_RESTRICT src,
                                      size_t              bytes) SHZ_NOEXCEPT;

/*! Copies \p bytes from \p src to \p dst in 32-byte chunks, using the Store Queues and XMTRX.

    Equiavalent to shz_sq_memcpy32(), except copying is done through XMTRX.

    \warning
    This routine clobbers XMTRX.
*/
SHZ_ACCESS(write_only, 1, 3) SHZ_ACCESS(read_only, 2, 3)
SHZ_INLINE void* shz_sq_memcpy32_xmtrx(      void* SHZ_RESTRICT dst,
                                       const void* SHZ_RESTRICT src,
                                       size_t                   bytes) SHZ_NOEXCEPT;

/*! Specialized memcpy() variant for copying multiples of 64-bytes.

    Copies a from an 8-byte aligned buffer to a 32-byte aligned buffer, 64 bytes at a time.
    Returns the \p dst address.

    \warning
    \p src and \p dst buffers must not overlap.

    \warning
    \p dst must be 32-byte aligned, while \p src can be only 8-byte aligned. \p bytes must
    be a multiple of 64.
*/
SHZ_ACCESS(write_only, 1, 3) SHZ_ACCESS(read_only, 2, 3)
SHZ_INLINE void* shz_memcpy64(      void* SHZ_RESTRICT dst,
                              const void* SHZ_RESTRICT src,
                                   size_t              bytes) SHZ_NOEXCEPT;

/*! Specialized memcpy() variant for copying multiples of 128 bytes.

    Copies a from an 8-byte aligned buffer to a 32-byte aligned buffer, 128 bytes at a time.
    Returns the \p dst address.

    \warning
    \p src and \p dst buffers must not overlap.

    \warning
    \p dst must be 32-byte aligned, while \p src can be only 8-byte aligned. \p bytes must
    be a multiple of 128.
*/
SHZ_ACCESS(write_only, 1, 3) SHZ_ACCESS(read_only, 2, 3)
SHZ_INLINE void* shz_memcpy128(      void* SHZ_RESTRICT dst,
                               const void* SHZ_RESTRICT src,
                                    size_t              bytes) SHZ_NOEXCEPT;

//! @}

/*! \name  Constant-sized Operations
    \brief Specialized routines for operating on statically sized buffers.
    @{
*/

/*! Copies 8 shorts from \p src to \p dst.

    \warning
    \p src and \p dst buffers must not overlap.

    \warning
    \p dst and \p src must both be aligned by at least two bytes.
*/
SHZ_ACCESS(write_only, 1) SHZ_ACCESS(read_only, 2)
SHZ_INLINE void shz_memcpy2_8(      void* SHZ_RESTRICT dst,
                              const void* SHZ_RESTRICT src) SHZ_NOEXCEPT;

/*! Copies 16 shorts from \p src to \p dst.

    \warning
    \p src and \p dst buffers must not overlap.

    \warning
    \p dst and \p src must both be aligned by at least two bytes.
*/
SHZ_ACCESS(write_only, 1) SHZ_ACCESS(read_only, 2)
SHZ_INLINE void shz_memcpy2_16(      void* SHZ_RESTRICT dst,
                               const void* SHZ_RESTRICT src) SHZ_NOEXCEPT;

/*! Sets the values of the 16 shorts pointed to by \p dst to the given \p value.

    \warning
    \p dst must be aligned by at least two bytes.
*/
SHZ_ACCESS(write_only, 1)
SHZ_INLINE void shz_memset2_16(void* dst, uint16_t value) SHZ_NOEXCEPT;

/*! Copies 16 4-byte, long values from \p src to \p dst.

    \warning
    \p src and \p dst buffers must not overlap.

    \warning
    The \p src and \p dst buffers must both be at least 4-byte aligned.
*/
SHZ_ACCESS(write_only, 1) SHZ_ACCESS(read_only, 2)
SHZ_INLINE void shz_memcpy4_16(      void* SHZ_RESTRICT dst,
                               const void* SHZ_RESTRICT src) SHZ_NOEXCEPT;

/*! Copies 32 bytes from \p p1 to \p p2 as a single chunk.

    \warning
    \p dst must be 32-byte aligned, while \p src can be only 8-byte aligned.
*/
SHZ_ACCESS(write_only, 1) SHZ_ACCESS(read_only, 2)
SHZ_INLINE void shz_memcpy32_1(      void* SHZ_RESTRICT dst,
                               const void* SHZ_RESTRICT src) SHZ_NOEXCEPT;

/*! Swaps the values within the given 32-byte buffers.

    \warning
    \p p1 and \p p2 must be at least 8-byte aligned.
*/
SHZ_ACCESS(read_write, 1) SHZ_ACCESS(read_write, 2)
SHZ_INLINE void shz_memswap32_1(void* SHZ_RESTRICT p1,
                                void* SHZ_RESTRICT p2) SHZ_NOEXCEPT;

/*! Swaps the values within the given 32-byte buffers, using XMTRX.

    Equivalent to shz_memcpy32_1(), except copying is done through XMTRX.

    \warning
    This routine clobbers XMTRX!
*/
SHZ_ACCESS(read_write, 1) SHZ_ACCESS(read_write, 2)
SHZ_INLINE void shz_memswap32_1_xmtrx(void* SHZ_RESTRICT p1,
                                      void* SHZ_RESTRICT p2) SHZ_NOEXCEPT;

/*! Copies \p src to \p dst in a single 32-byte transaction using the Store Queues.

    \note
    The Store Queues bypass the SH4's data-cache! They are typically used to
    transfer to *external memory* and are slower for memory-to-memory transactions.

    \warning
    \p dst must be at least 4-byte aligned, while \p src must be at least 8-byte aligned.

    \sa shz_memcpy32()
*/
SHZ_ACCESS(write_only, 1) SHZ_ACCESS(read_only, 2)
SHZ_INLINE void* shz_sq_memcpy32_1(      void* SHZ_RESTRICT dst,
                                   const void* SHZ_RESTRICT src) SHZ_NOEXCEPT;


/*! Copies \p src to \p dst in a single 32-byte transaction using the Store Queues and XMTRX.

    Equivalent to shz_sq_memcpy32_1(), except copying is done through XMTRX.

    \warning
    This routine clobberx XMTRX.

    \sa shz_memcpy32()
*/
SHZ_ACCESS(write_only, 1) SHZ_ACCESS(read_only, 2)
SHZ_INLINE void* shz_sq_memcpy32_1_xmtrx(     void* SHZ_RESTRICT dst,
                                        const void* SHZ_RESTRICT src) SHZ_NOEXCEPT;

/*! Intrinsic around the SH4 `MOVCA.L` instruction.

    Preallocates the cache-line containing \p src.

    Zero-initializes all 32-bytes within the \p src cache-line,
    setting the valid bit to `1`.
*/
SHZ_ACCESS(write_only, 1)
SHZ_INLINE void shz_dcache_alloc_line(void* src) SHZ_NOEXCEPT;

//! @}

#include "inline/shz_mem.inl.h"

SHZ_DECLS_END

#endif
