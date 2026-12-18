#include "shz_memcpy_plot.hpp"

void memcpy_plot::run_typed() {
    struct alignas(8) a8 { uint8_t bytes[8]; };

    [&]<size_t... Is>(std::index_sequence<Is...>) {
        (typed<uint32_t, Is + 1>("typed_u32"), ...);
        (typed<uint16_t, Is + 1>("typed_u16"), ...);
    }(std::make_index_sequence<32>{});

    [&]<size_t... Is>(std::index_sequence<Is...>) {
        (typed<a8,       (Is + 1) * 8>("typed_a8"), ...);
        (typed<uint32_t, (Is + 1) * 8>("typed_u32_8"), ...);
    }(std::make_index_sequence<8>{});
}
