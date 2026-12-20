#if __has_include("shz_memset_plot_pad.inc")
#   include "shz_memset_plot_pad.inc"
#endif

#ifndef SHZ_MEMSET_PLOT_PAD
#   define SHZ_MEMSET_PLOT_PAD 0
#endif

#define SHZ_MEMSET_PLOT_STR_(x) #x
#define SHZ_MEMSET_PLOT_STR(x)  SHZ_MEMSET_PLOT_STR_(x)

__attribute__((noinline, aligned(32))) void shz_memset_plot_pad() {
#if SHZ_MEMSET_PLOT_PAD
    asm volatile(".skip " SHZ_MEMSET_PLOT_STR(SHZ_MEMSET_PLOT_PAD));
#endif
}
