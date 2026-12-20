#if __has_include("shz_memmove_plot_pad.inc")
#   include "shz_memmove_plot_pad.inc"
#endif

#ifndef SHZ_MEMMOVE_PLOT_PAD
#   define SHZ_MEMMOVE_PLOT_PAD 0
#endif

#define SHZ_MEMMOVE_PLOT_STR_(x) #x
#define SHZ_MEMMOVE_PLOT_STR(x)  SHZ_MEMMOVE_PLOT_STR_(x)

__attribute__((noinline, aligned(32))) void shz_memmove_plot_pad() {
#if SHZ_MEMMOVE_PLOT_PAD
    asm volatile(".skip " SHZ_MEMMOVE_PLOT_STR(SHZ_MEMMOVE_PLOT_PAD));
#endif
}
