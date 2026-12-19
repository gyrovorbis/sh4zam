#if __has_include("shz_memcpy_plot_pad.inc")
#   include "shz_memcpy_plot_pad.inc"
#endif

#ifndef SHZ_MEMCPY_PLOT_PAD
#   define SHZ_MEMCPY_PLOT_PAD 0
#endif

#define SHZ_MEMCPY_PLOT_STR_(x) #x
#define SHZ_MEMCPY_PLOT_STR(x)  SHZ_MEMCPY_PLOT_STR_(x)

__attribute__((noinline, aligned(32))) void shz_memcpy_plot_pad() {
#if SHZ_MEMCPY_PLOT_PAD
    asm volatile(".skip " SHZ_MEMCPY_PLOT_STR(SHZ_MEMCPY_PLOT_PAD));
#endif
}
