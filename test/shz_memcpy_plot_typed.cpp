#include "shz_memcpy_plot.hpp"

void memcpy_plot::run_typed() {
    [&]<size_t... Is>(std::index_sequence<Is...>) {
        (typed<uint32_t, Is + 1>("typed_u32"), ...);
        (typed<uint16_t, Is + 1>("typed_u16"), ...);
    }(std::make_index_sequence<32>{});
}
