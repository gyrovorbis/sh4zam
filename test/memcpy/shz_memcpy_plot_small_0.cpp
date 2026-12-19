#include "shz_memcpy_plot.hpp"

void memcpy_plot::run_small_const_0() {
    small_const<0 * 64 + 1>(std::make_index_sequence<64>{});
}
