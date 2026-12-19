#include "shz_memcpy_plot.hpp"

void shz_memcpy_plot_pad();

int main(int, char*[]) {
    asm volatile("" : : "r" (&shz_memcpy_plot_pad));

    const bool ok = memcpy_plot{}.run();
    std::println("memcpy_plot: {}", ok? "PASSED" : "FAILED");
    return ok? 0 : 1;
}
