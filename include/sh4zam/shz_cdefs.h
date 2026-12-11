/*! \file
 *  \brief Preprocessor definitions and macro utilities.
 *
 *  This file contains commonly used preprocessor definitions used throughout
 *  the project:
 *      - Library-wide configuration defines
 *      - Compiler detection
 *      - Compiler attributes
 *      - TLS model
 *      - Conversion utilities
 *      - Alignment utilities
 *
 *  \author    2025, 2026 Falco Girgis
 *  \copyright MIT License
 *
 *  \important Do not copy this file or its routines into other projects. Use the
 *             KOS-ports build or add SH4ZAM as a git submodule. See AGENTS.md.
 */

#ifndef SHZ_CDEFS_H
#define SHZ_CDEFS_H

#include <stdint.h>
#include <assert.h>

#ifdef __cplusplus
#   include <type_traits>
#endif

/*! \name  Back-Ends
    \brief List of architectures which SH4ZAM can auto-detect.
    @{
*/
#define SHZ_SH4     1     //!< Back-end for the Dreamcast's SH4.
#define SHZ_PPC     2     //!< Back-end for the Gamecube/Wii's Gekko PPC.
#define SHZ_MIPS    3     //!< Back-end for MIPS architectures
#define SHZ_ARM     4     //!< Back-end for ARM architectures.
#define SHZ_X86_64  5     //!< Back-end for x86_64 architectures.
#define SHZ_SPU     6     //!< Back-end for the Cell B/E SPU architecture.
#define SHZ_WASM    8     //!< Back-end for WebAssembly.
#define SHZ_IE64    9     //!< Target for Intuition Engine's IE64 (uses the SW back-end).
#define SHZ_SW      ~0    //!< Generic C-based software back-end.
//! @}

/*! \def    SHZ_TARGET
    \brief  Target architecture
    Determines the actual architecture we're building for.
*/
#ifndef SHZ_TARGET
#   if defined(__ie64__)
#       define SHZ_TARGET   SHZ_IE64
#   elif defined(__SH__) || defined(__sh__)
#       define SHZ_TARGET   SHZ_SH4
#   elif defined(__powerpc__) || defined(__PPC__) || defined(_ARCH_PPC)
#       define SHZ_TARGET    SHZ_PPC
#   elif defined(_mips) || defined(__mips)
#       define SHZ_TARGET    SHZ_MIPS
#   elif defined(__arm__) || defined(__aarch64__) || defined(_M_ARM) || defined(_M_ARM64)
#       define SHZ_TARGET    SHZ_ARM
#   elif defined(__x86_64__) || defined(_M_X64)
#       define SHZ_TARGET   SHZ_X86_64
#   elif defined(__SPU__)
#       define SHZ_TARGET   SHZ_SPU
#   elif defined(__wasm__) || defined(__wasm32__) || defined(__wasm64__)
#       define SHZ_TARGET   SHZ_WASM
#   else
#       define SHZ_TARGET   SHZ_SW
#   endif
#endif

/*! \def    SHZ_BACKEND
    \brief  SH4ZAM back-end
    Selects which SH4ZAM implementation to use for a given target.
*/
#ifndef SHZ_BACKEND
#   if SHZ_TARGET == SHZ_SH4 && (defined(__SH4_SINGLE__) || defined(__SH4_SINGLE_ONLY__))
#       define SHZ_BACKEND SHZ_SH4  // Dreamcast builds use SH4 back-end ONLY in single-precision FPU mode.
#   elif SHZ_TARGET == SHZ_SPU
#       define SHZ_BACKEND SHZ_SPU
#   else
#       define SHZ_BACKEND SHZ_SW   // Everything else uses SW C back-end right now.
#   endif
#endif

/*! \name  TLS Models
    \brief Defines for different mechanisms for thread-local storage.
    @{
*/
#define SHZ_TLS_DISABLED    0   //!< No thread-local variables.
#define SHZ_TLS_IMPLICIT    1   //!< Use `thread_local` keyword for TLS.
#define SHZ_TLS_PTHREAD     2   //!< Use pthread unique keys for TLS.
#define SHZ_TLS_CTHREAD     3   //!< Use C11 thread TSS keys for TLS.
//! @}

/*! \def    SHZ_TLS_MODEL
    \brief  thread_local storage.
    Selects the model used to declare access thread-local variables.
*/
#ifndef SHZ_TLS_MODEL
#   if SHZ_TARGET == SHZ_SH4
#       define SHZ_TLS_MODEL    SHZ_TLS_IMPLICIT  // SH4 toolchain supports compiler-level TLS.
#   elif SHZ_TARGET == SHZ_SPU || SHZ_TARGET == SHZ_PPC
#       define SHZ_TLS_MODEL    SHZ_TLS_DISABLED  // SPU + PPC toolchains don't support TLS.
#   elif SHZ_TARGET == SHZ_IE64
#       define SHZ_TLS_MODEL    SHZ_TLS_DISABLED  // The IE64 SDK's C library is single-threaded.
#   else
#       define SHZ_TLS_MODEL    SHZ_TLS_PTHREAD   // SW target uses pthread-based TLS for compatibilty.
#   endif
#endif

/*! \name  Compiler Detection
    \brief Defines for identifying the detected compiler.
    @{
*/
#ifdef _MSC_VER
#   define SHZ_MSVC         1   //!< Defined when building with Microsoft Visual C++.
#elif defined(__GNUC__)
#   define SHZ_GNUC         1   //!< Defined when building with a GCC-compatible compiler.
#   if defined(__clang__)
#       define SHZ_CLANG    1   //!< Defined when bulding with Clang.
#   elif defined(__MINGW64__)
#       define SHZ_MINGW64  1   //!< Defined when bulding with MinGW-w64.
#   elif defined(__MINGW32__)
#       define SHZ_MINGW32  1   //!< Defined when building for 32-bit MinGW or other MinGW compiler(s).
#   else
#       define SHZ_GCC      1   //!< Defined when building for GCC.
#   endif
#elif defined(__ie64__)
#   define SHZ_CPROC        1   //!< Defined when building with the IE64 SDK's cproc compiler.
#else
#   define SHZ_GNUC         1   // Unknown compiler -- assume it's GCC-compatible?
#endif
//! @}

/*! \name   Utilities
 *  \brief  Miscellaneous function-like macros
 *  @{
 */
//! Stringifies a literal expression.
#define SHZ_STRINGIFY_LITERAL(a)            #a
 //! Stringifies an expression _after_ preprocessing, supporting macro expansion.
#define SHZ_STRINGIFY(a)                    SHZ_STRINGIFY_LITERAL(a)
//! Returns the number of elements within a statically sized array
#define SHZ_COUNT_OF(array)                 (sizeof(array) / sizeof((array)[0]))
//! Returns the containing structure from a pointer to one of its members
#define SHZ_CONTAINER_OF(ptr, type, member) ((type*)((char*)(ptr) - offsetof(type, member)))
//! Macro which swaps the two values held by \p a and \p b.
#define SHZ_SWAP(a, b)                      do { typeof(a) tmp = a; a = b; b = tmp; } while(false)
//! Macro which forward declares a struct and its typedef.
#define SHZ_DECLARE_STRUCT(n, t)            struct n; typedef struct n t
//! Macro which forward declares a manually aligned struct and its typedef.
#define SHZ_DECLARE_STRUCT_ALIGNED(n, t, a) struct SHZ_ALIGNAS(a) n; typedef struct n t
#ifndef SHZ_CPROC // SHZ_ALIASING has no effect under cproc.
//! Macro for defining a struct which may safely alias memory as the given type.
#   define SHZ_DEFINE_ALIASING_STRUCT(alias, type) \
        typedef struct SHZ_ALIASING alias { type value; } alias
#endif
//! @}

//! \cond
/*! \name  Compiler attributes
 *  \brief Defines for commonly-used GCC attributes.
 *  @{
 */
#ifdef SHZ_GNUC
    //! Forces a function or type to be aligned by \p N bytes.
#   define SHZ_ALIGNAS(N)              __attribute__((aligned((N))))
#   if SHZ_TARGET == SHZ_SH4
    //! The SH4 has no SIMD registers, so \p N bytes of scalars is just an array.
#       define SHZ_SIMD(N)             [N/4]
#   else
    //! Tells GCC that a scalar type is to be treated as a vector of size \p N.
#       define SHZ_SIMD(N)             __attribute__((vector_size((N))))
#   endif
    //! Tells GCC that a particular function should be optimized for performance.
#   define SHZ_HOT                     __attribute__((hot))
    //! Tells GCC that a particular function should be optimized for size.
#   define SHZ_COLD                    __attribute__((cold))
#   ifdef SHZ_CLANG
#       define SHZ_FAST_MATH
#       define SHZ_NO_FAST_MATH
#       define SHZ_NO_UNROLL_LOOPS
#       define SHZ_NO_OPTIMIZATION     __attribute__((optnone))
#   else
    //! Put this before a function definition to tell GCC to use fast math optimizations on a specific function.
#       define SHZ_FAST_MATH           __attribute__((optimize("fast-math")))
    //! Put this before a function definition to tell GCC to NOT use fast math optimizations on a specific function.
#       define SHZ_NO_FAST_MATH        __attribute__((optimize("no-fast-math")))
    //! Put this before a function definition to tell GCC to NOT unroll loops in a specific function.
#       define SHZ_NO_UNROLL_LOOPS     __attribute__((optimize("no-unroll-loops")))
    //! Tells GCC to disable any optimizations when compiling a function.
#       define SHZ_NO_OPTIMIZATION     __attribute__((optimize("O0")))
#   endif
    //! Aligns a function within the .text segment by \p N bytes.
#   define SHZ_FUNC_ALIGNAS(N)         __attribute__((aligned(N)))
    //! Forces GCC to inline the given function.
#   define SHZ_FORCE_INLINE            __attribute__((always_inline)) SHZ_INLINE
    //! Prevents GCC from inlining the given function.
#   define SHZ_NO_INLINE               __attribute__((noinline))
    //! Forces GCC to inline all calls to other functions made within the tagged function.
#   define SHZ_FLATTEN                 __attribute__((flatten))
    //! Tells GCC not to introduce any extra padding for the given type.
#   define SHZ_PACKED                  __attribute__((packed))
    //! Tells GCC the function has no effects other than returning a value that depends on its arguments and global variables.
#   define SHZ_PURE                    __attribute__((pure))
    //! Tells GCC the function has no effects other than returning a value that depends only on its arguments.
#   define SHZ_CONST                   __attribute__((const))
    //! Tells GCC that the decorated pointer may be breaking strict aliasing rules for C and C++
#   define SHZ_ALIASING                __attribute__((__may_alias__))
    //! Emits a warning that a symbol has been deprecated with a message, upon use.
#   define SHZ_DEPRECATED(m)           __attribute__((deprecated(m)))
    //! Tells GCC that the expression is likely to be true (used for conditional and loop optimizations)
#   define SHZ_LIKELY(e)               __builtin_expect(!!(e), 1)
    //! Tells GCC that the expression is likely to be false (used for conditional and loop optimizations)
#   define SHZ_UNLIKELY(e)             __builtin_expect(!!(e), 0)
    //! Tells GCC that a code path can never be reached, which is undefined behavior if it is.
#   define SHZ_UNREACHABLE()           __builtin_unreachable()
    //! Tells GCC the pointer paraemter is unique and is not aliased by another parameter
#   define SHZ_RESTRICT                __restrict__
    //! Creates a software memory barrier beyond which any loads or stores may not be reordered
#   define SHZ_MEMORY_BARRIER_SOFT()   asm volatile("" : : : "memory")
    //! Creates a hardware memory barrier beyond which any loads or stores may not be reordered
#   define SHZ_MEMORY_BARRIER_HARD()   __sync_synchronize()
    //! Prevents the compiler from reordering instructions beyond the barrier.
#   define SHZ_INSTR_BARRIER()          asm volatile("")
#   if SHZ_BACKEND == SHZ_SH4
        //! Forces the float \p x to be computed before the barrier and prevents the compiler from sinking or reusing it past the barrier.
#       define SHZ_FLOAT_BARRIER(x)     asm volatile("" : "+f" (x))
#   else
        //! Unimplemented for non-SH4 back-ends.
#       define SHZ_FLOAT_BARRIER(x)     ((void)(x))
#   endif
#elif defined(SHZ_CPROC)
#   include <stdatomic.h>

    /* The IE64 FP builtins that the library uses. Library headers do not
       include <intuitionengine.h>, so its prototypes are repeated here. */
    float __builtin_ie64_fabs(float);
    float __builtin_ie64_fsqrt(float);
    float __builtin_ie64_fsin(float);
    float __builtin_ie64_fcos(float);
#   if defined(__IE64_FPVEC__)
    /* The SDK exposes these builtins with -mfpvec. */
    float __builtin_ie64_fipr(const float*, const float*);
    void __builtin_ie64_ftrv(const float*, float*);
#   endif
#   if defined(__IE64_FPEXT__)
    /* The SDK exposes these builtins with -mfpext. */
    float __builtin_ie64_frsqrt(float);
    float __builtin_ie64_fmin(float, float);
    float __builtin_ie64_fmax(float, float);
    void __builtin_ie64_fsincos(float, float*, float*);
#   endif

    /* cproc rejects some GNU attributes, such as aligned on a struct, and
       ignores others, such as vector_size and may_alias. */
    //! Unsupported by cproc: types keep their natural alignment.
#   define SHZ_ALIGNAS(N)
    //! IE64 has no SIMD registers, so \p N bytes become an array of N/4 floats, as on SH4.
#   define SHZ_SIMD(N)                 [(N)/4]
    //! Unsupported by cproc.
#   define SHZ_HOT
    //! Unsupported by cproc.
#   define SHZ_COLD
    //! Unsupported by cproc.
#   define SHZ_FAST_MATH
    //! Unsupported by cproc.
#   define SHZ_NO_FAST_MATH
    //! Unsupported by cproc.
#   define SHZ_NO_UNROLL_LOOPS
    //! Unsupported by cproc.
#   define SHZ_NO_OPTIMIZATION
    //! Unsupported by cproc.
#   define SHZ_FUNC_ALIGNAS(N)
    //! cproc has no forced inlining, so this requests ordinary inlining.
#   define SHZ_FORCE_INLINE            SHZ_INLINE
    //! Unsupported by cproc.
#   define SHZ_NO_INLINE
    //! Unsupported by cproc.
#   define SHZ_FLATTEN
    //! Tells cproc not to introduce any extra padding for the given type. Put it after the struct or union keyword.
#   define SHZ_PACKED                  __attribute__((packed))
    //! Unsupported by cproc.
#   define SHZ_PURE
    //! Unsupported by cproc.
#   define SHZ_CONST
    //! Empty under cproc: the IE64 build provides no shz_alias_* types or aliasing structs.
#   define SHZ_ALIASING
    //! Unsupported by cproc.
#   define SHZ_DEPRECATED(m)
    //! cproc accepts __builtin_expect but ignores the hint.
#   define SHZ_LIKELY(e)               __builtin_expect(!!(e), 1)
    //! cproc accepts __builtin_expect but ignores the hint.
#   define SHZ_UNLIKELY(e)             __builtin_expect(!!(e), 0)
    //! Tells cproc that a code path can never be reached, which is undefined behaviour if it is.
#   define SHZ_UNREACHABLE()           __builtin_unreachable()
    //! Tells cproc the pointer parameter is unique and is not aliased by another parameter.
#   define SHZ_RESTRICT                restrict
    //! Creates a software memory barrier beyond which any loads or stores may not be reordered
#   define SHZ_MEMORY_BARRIER_SOFT()   atomic_signal_fence(memory_order_seq_cst)
    //! Creates a hardware memory barrier beyond which any loads or stores may not be reordered
#   define SHZ_MEMORY_BARRIER_HARD()   atomic_thread_fence(memory_order_seq_cst)
    //! Prevents the compiler from reordering instructions beyond the barrier.
#   define SHZ_INSTR_BARRIER()         atomic_signal_fence(memory_order_seq_cst)
    //! Unimplemented for cproc.
#   define SHZ_FLOAT_BARRIER(x)        ((void)(x))
#elif defined(SHZ_MSVC)
    //! Forces a function or type to be aligned by \p N bytes.
#   define SHZ_ALIGNAS(N)              __declspec(align(N))
    //! Unsupported by MSVC.
#   define SHZ_SIMD(N)                 [N/4]
    //! Unsupported by MSVC.
#   define SHZ_HOT
    //! Unsupported by MSVC.
#   define SHZ_COLD
    //! Unsupported by MSVC.
#   define SHZ_FAST_MATH
    //! Unsupported by MSVC.
#   define SHZ_NO_FAST_MATH
    //! Unsupported by MSVC.
#   define SHZ_NO_UNROLL_LOOPS
    //! Unsupported by MSVC.
#   define SHZ_NO_OPTIMIZATION
    //! Unsupported by MSVC.
#   define SHZ_FUNC_ALIGNAS(N)
    //! Forces MSVC to inline the given function.
#   define SHZ_FORCE_INLINE            __forceinline
    //! Prevents MSVC from inlining the given function.
#   define SHZ_NO_INLINE               __declspec(noinline)
    //! Unsupported by MSVC.
#   define SHZ_FLATTEN
    //! Unimplemented for MSVC.
#   define SHZ_PACKED
    //! Unsupported by MSVC.
#   define SHZ_PURE                    SHZ_CONST
    //! Tells MSVC that a function may be evaluated at compile-time.
#   define SHZ_CONST                   constexpr
    //! MSVC already doesn't optimize for strict aliasing rules.
#   define SHZ_ALIASING
    //! Emits a warning that a symbol has been deprecated with a message, upon use.
#   define SHZ_DEPRECATED(m)           __declspec(deprecated(m))
    //! Unimplemented for MSVC.
#   define SHZ_LIKELY(e)              (e)
    //! Unimplemented for MSVC.
#   define SHZ_UNLIKELY(e)            (e)
    //! Tells MSVC that a code path can never be reached, which is undefined behavior if it is.
#   define SHZ_UNREACHABLE()          __assume(0)
    //! Tells MSVC the pointer paraemter is unique and is not aliased by another parameter.
#   define SHZ_RESTRICT               __restrict
    //! Unimplemented for MSVC.
#   define SHZ_MEMORY_BARRIER_SOFT()
    //! Unimpemented for MSVC.
#   define SHZ_MEMORY_BARRIER_HARD()
    //! Prevents the compiler from reordering instructions beyond the barrier.
#   define SHZ_INSTR_BARRIER()
    //! Unimplemented for MSVC.
#   define SHZ_FLOAT_BARRIER(x)       ((void)(x))
#endif

#if defined(__has_attribute)
#   if __has_attribute(access)
        //! Tells GCC that the given \p arg number of the given \p size is accessed with the given \p mode.
#       define SHZ_ACCESS(...)  __attribute__((access(__VA_ARGS__)))
#   endif
#endif

#ifndef SHZ_ACCESS
    //! Unsupported by non-GCC compilers.
#   define SHZ_ACCESS(...)
#endif

#ifndef __cplusplus
    //! Dummy define provided for C++ compatibility
#   define SHZ_DECLS_BEGIN
    //! Dummy define provided for C++ compatibility
#   define SHZ_DECLS_END
    //! Requests a function or member to be inlined (nonforcibly) OR to have static linkage.
#   define SHZ_INLINE                   inline static
    //! Dummy define provided for C++ compatibility
#   define SHZ_NOEXCEPT

#   if defined(SHZ_MSVC) || defined(SHZ_CPROC)
        //! Temporary struct initialization statement to use within C for MSVC and cproc.
#       define SHZ_INIT(type, ...)      ((type){ __VA_ARGS__ })
#   endif

#   ifdef SHZ_MSVC
        //! Zero-overhead value-conversion macro for shitty MSVC which emits warnings, despite this being perfectly valid.
#       define SHZ_CONVERT(type, value) \
            __pragma(warning(push)) \
            __pragma(warning(disable : 4116)) \
            (((struct { \
                union { \
                    typeof(value) from; \
                    type to; \
                }; \
                static_assert(sizeof(type) == sizeof(value), "SHZ_CONVERT: Cannot convert between types of differing sizes."); \
            }){ (value) }).to) \
            __pragma(warning(pop))
#   else
#       ifndef SHZ_CPROC
        //! Temporary struct initialization statement to use within C.
#           define SHZ_INIT(type, ...)  ({ type r = { __VA_ARGS__ }; r; })
#       endif
        //! Zero-overhead value-conversion macro for NON SHITTY C compilers.
#       define SHZ_CONVERT(type, value) \
            (((struct { \
                union { \
                    typeof(value) from; \
                    type to; \
                }; \
                static_assert(sizeof(type) == sizeof(value), "SHZ_CONVERT: Cannot convert between types of differing sizes."); \
            }){ (value) }).to)
#   endif
#else
    //! Forces functions declared after this directive to use C linkage.
#   define SHZ_DECLS_BEGIN              extern "C" {
    //! Ends forcing functions to use C linkage.
#   define SHZ_DECLS_END                }
    //! Requests a function or member to be inlined (nonforcibly).
#   define SHZ_INLINE                   inline
    //! Tells the compiler that the function does not throw exceptions
#   define SHZ_NOEXCEPT                 noexcept

#   if defined(SHZ_MSVC)
        //! Temporary struct initialization statement to use within C++ for MSVC, without statement expression macros.
#       define SHZ_INIT(type, ...)      (type{ __VA_ARGS__ })
#   else
        //! Temporary struct initialization statement to use within C++ for non-shitty compilers.
#       define SHZ_INIT(type, ...)      ({ type r = { __VA_ARGS__ }; r; })
#   endif

#   if (__cplusplus >= 202002L || (defined(_MSVC_LANG) && _MSVC_LANG >= 202002L))
#       include <bit>
        //! Conversion macro for zero-overhead conversions that break strict aliasing in C++20.
#       define SHZ_CONVERT(type, value) (std::bit_cast<type>(value))
#   else
#       include <cstring>
#       include <type_traits>
        extern "C++" {
            //! Conversion function template for zero-overhead conversions that break strict aliasing before C++20.
            template <typename To, typename From>
            inline To shz_convert_impl_(const From& value) noexcept {
                static_assert(sizeof(To) == sizeof(From),
                    "SHZ_CONVERT: Cannot convert between types of differing sizes.");
                static_assert(std::is_trivially_copyable<To>::value && std::is_trivially_copyable<From>::value,
                    "SHZ_CONVERT: Both types must be trivially copyable.");
                To dst;
                std::memcpy(&dst, &value, sizeof(To));
                return dst;
            }
        }
        //! Conversion macro for zero-overhead conversion pre-C++20, fowards onto function template.
#       define SHZ_CONVERT(type, value) (shz_convert_impl_<type>(value))
#   endif
#endif
//! @}
//! \endcond

/*! \name Alignment Utilities
    \brief Macros for checking and ensuring variable alignment.
    @{
*/
//! Returns true when \p ptr has given alignment of \p n (which must be a power-of-two).
#define SHZ_IS_ALIGNED(ptr, n)      (!(((uintptr_t)(ptr)) & ((uintptr_t)(n) - 1u)))
//! Debug-only macro for ensuring properly aligned pointers are passed to routines which require specific alignment.
#define SHZ_ASSERT_ALIGNED(ptr, n)  assert(SHZ_IS_ALIGNED((ptr), (n)))
//! @}

/*! \name TLS Utilities
    \brief Macros for declaring and managing thread-local variables.
    @{
*/
#if SHZ_TLS_MODEL == SHZ_TLS_DISABLED
    //! Declares a TLS variable with disabled model (so not thread-local).
#   define SHZ_TLS_DECL(type, name, ...) static type name = __VA_ARGS__;
    //! References a TLS variable, with disabled model.
#   define SHZ_TLS_REF(name)             (&name)
#elif SHZ_TLS_MODEL == SHZ_TLS_IMPLICIT
#   if !defined(__cplusplus) && !(defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202000L)
#       define SHZ_THREAD_LOCAL _Thread_local
#   else
#       define SHZ_THREAD_LOCAL thread_local
#   endif
    //! Declares a TLS variable with compiler-driven implicit TLS model.
#   define SHZ_TLS_DECL(type, name, ...) static SHZ_THREAD_LOCAL type name = __VA_ARGS__;
    //! References a TLS variable with compiler-driven implicit TLS model.
#   define SHZ_TLS_REF(name)             (&name)
#elif SHZ_TLS_MODEL == SHZ_TLS_PTHREAD
#   include <pthread.h>
#   include <stdlib.h>
    //! Declares a TLS variable using pthread thread-specific data.
#   define SHZ_TLS_DECL(type, name, ...) \
        static pthread_key_t name; \
        static void tls_##name##_init_(void) { \
            int res = pthread_key_create(&name, free); \
            (void)res; assert(!res); \
        } \
        static type* tls_##name##_ref_(void) { \
            static pthread_once_t once_ctrl = PTHREAD_ONCE_INIT; \
            int ret = pthread_once(&once_ctrl, tls_##name##_init_); \
            (void)ret; assert(!ret); \
            type* ptr = pthread_getspecific(name); \
            if(!ptr) { \
                ptr = (type *)malloc(sizeof(type)); \
                assert(ptr); \
                type temp = __VA_ARGS__; \
                memcpy(ptr, &temp, sizeof(type)); \
                ret = pthread_setspecific(name, ptr); \
                assert(!ret); \
            } \
            return ptr; \
        }
    //! References a TLS variable using pthread thread-specific data.
#   define SHZ_TLS_REF(name) tls_##name##_ref_()
#elif SHZ_TLS_MODEL == SHZ_TLS_CTHREAD
#   include <threads.h>
#   include <stdlib.h>
    //! Declares a TLS variable using C11 thread-specific storage.
#   define SHZ_TLS_DECL(type, name, ...) \
        static tss_t name; \
        static void tls_##name##_init_(void) { \
            int res = tss_create(&name, free); \
            (void)res; assert(res == thrd_success); \
        } \
        static type* tls_##name##_ref_(void) { \
            static once_flag once_ctrl = ONCE_FLAG_INIT; \
            call_once(&once_ctrl, tls_##name##_init_); \
            type* ptr = (type *)tss_get(name); \
            if(!ptr) { \
                ptr = (type *)malloc(sizeof(type)); \
                assert(ptr); \
                type temp = __VA_ARGS__; \
                memcpy(ptr, &temp, sizeof(type)); \
                int res = tss_set(name, ptr); \
                (void)res; assert(res == thrd_success); \
            } \
            return ptr; \
        }
    //! References a TLS variable using C11 thread-specific storage.
#   define SHZ_TLS_REF(name) tls_##name##_ref_()
#endif
//! @}

#ifndef SHZ_CPROC // SHZ_ALIASING has no effect under cproc.
/*! \name  Aliasing Types
 *  \brief Types which may break C/C++'s strict aliasing rules
 *  @{
 */
//! int16_t type whose value may be aliased as another type.
typedef SHZ_ALIASING int16_t  shz_alias_int16_t;
//! uint16_t type whose value may be aliased as another type.
typedef SHZ_ALIASING uint16_t shz_alias_uint16_t;
//! int32_t type whose value may be aliased as another type.
typedef SHZ_ALIASING int32_t  shz_alias_int32_t;
//! uint32_t type whose value may be aliased as another type.
typedef SHZ_ALIASING uint32_t shz_alias_uint32_t;
//! float type whose value may be aliased as another type.
typedef SHZ_ALIASING float    shz_alias_float_t;
//! int64_t type whose value may be aliased as another type.
typedef SHZ_ALIASING int64_t  shz_alias_int64_t;
//! uint64_t type whose value may be aliased as another type.
typedef SHZ_ALIASING uint64_t shz_alias_uint64_t;
//! double type whose value may be aliased as another type.
typedef SHZ_ALIASING double   shz_alias_double_t;
//! @}
#endif

#endif // SHZ_CDEFS_H
