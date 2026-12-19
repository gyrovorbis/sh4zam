#include "shz_memcpy_plot.hpp"

void memcpy_plot::run_large_const(size_t soff, size_t doff) {
    [&]<size_t... Is>(std::index_sequence<Is...>) {
        (constant<SMALL_MAX + Is * LARGE_STEP>("large", soff, doff), ...);
    }(std::make_index_sequence<LARGE_COUNT>{});
}

void memcpy_plot::run_smallalign_const(size_t soff, size_t doff) {
    constant<align_sizes[0]>("smallalign", soff, doff);
    constant<align_sizes[1]>("smallalign", soff, doff);
    constant<align_sizes[2]>("smallalign", soff, doff);
}

void memcpy_plot::run_midalign_const(size_t soff, size_t doff) {
    [&]<size_t... Is>(std::index_sequence<Is...>) {
        (constant<mid_sizes[Is]>("midalign", soff, doff), ...);
    }(std::make_index_sequence<std::size(mid_sizes)>{});
}
