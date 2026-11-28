#ifndef SHZ_IE64_GUEST_H
#define SHZ_IE64_GUEST_H

#include <stdint.h>

#define IE_SYSINFO_FEATURES 0x0f2410u
#define IE_SYSINFO_EXIT 0x0f241cu
#define IE_SYSINFO_FEATURE_EXIT 0x20u
#define IE_SYSINFO_FEATURE_IE64_FPVEC 0x200u
#define IE_SYSINFO_FEATURE_IE64_FPEXT 0x800u

_Noreturn void __builtin_ie64_halt(void);

/* Halt after reporting, so nothing runs after the result. */
static inline _Noreturn void shz_guest_exit(uint32_t status)
{
    if (*(volatile const uint32_t *)(uintptr_t)IE_SYSINFO_FEATURES & IE_SYSINFO_FEATURE_EXIT)
        *(volatile uint32_t *)(uintptr_t)IE_SYSINFO_EXIT = status;
    __builtin_ie64_halt();
}

/* Builds that use FIPR and FTRV, or the FP extension, treat a missing
   feature bit as a failed check, before any test can reach the instructions. */
static inline void shz_guest_require_features(void)
{
    uint32_t required = 0;
#if defined(__IE64_FPVEC__)
    required |= IE_SYSINFO_FEATURE_IE64_FPVEC;
#endif
#if defined(__IE64_FPEXT__)
    required |= IE_SYSINFO_FEATURE_IE64_FPEXT;
#endif
    if ((*(volatile const uint32_t *)(uintptr_t)IE_SYSINFO_FEATURES & required) != required)
        shz_guest_exit(74);
}

#endif
