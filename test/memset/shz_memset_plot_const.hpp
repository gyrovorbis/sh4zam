#ifndef SHZ_MEMSET_PLOT_CONST_HPP
#define SHZ_MEMSET_PLOT_CONST_HPP

#include "shz_memset_plot.hpp"

template<size_t Chunk>
void memset_plot::run_small_const() {
    [&]<size_t... Is>(std::index_sequence<Is...>) {
        (constant<Chunk * SMALL_CHUNK + Is + 1>("small", 0), ...);
    }(std::make_index_sequence<SMALL_CHUNK>{});
}

template<size_t>
void memset_plot::run_align_const(size_t doff) {
    [&]<size_t... Is>(std::index_sequence<Is...>) {
        (constant<align_sizes[Is]>("align", doff), ...);
    }(std::make_index_sequence<std::size(align_sizes)>{});
}

template<size_t>
void memset_plot::run_large_const(size_t doff) {
    [&]<size_t... Is>(std::index_sequence<Is...>) {
        (constant<(Is + 1) * LARGE_STEP>("large", doff), ...);
    }(std::make_index_sequence<LARGE_COUNT>{});
}

template<typename T>
void memset_plot::run_typed_const(const char* workload) {
    [&]<size_t... Is>(std::index_sequence<Is...>) {
        (constant<typed_sizes[Is], T>(workload, 0), ...);
    }(std::make_index_sequence<std::size(typed_sizes)>{});
}

#endif
