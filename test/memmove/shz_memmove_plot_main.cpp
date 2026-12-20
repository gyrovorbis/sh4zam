#include "shz_memmove_plot.hpp"

void shz_memmove_plot_pad();

void memmove_plot::verify(const sample& s, const void* returned) {
    bool ok = returned == buffer + s.dst();

    for(size_t i = 0; i < BUF; ++i) {
        const bool inside = i >= s.dst() && i < s.dst() + s.bytes;
        if(buffer[i] != pristine[inside? i - s.delta : i])
            ok = false;
    }

    if(!ok && ++failCount <= 8)
        std::println("FAIL {} {} (size {}) src+{} delta={} n={}",
                     s.workload, s.func, s.sizeArgs, s.soff, s.delta, s.bytes);
}

void memmove_plot::emit(const sample& s, uint64_t uncached, uint64_t cached) {
    csv += std::format("{},{},{},{},{},{},{},{},{}\n", s.workload, s.func, s.sizeArgs,
                       s.soff, s.delta, s.bytes, uncached, cached, unit);
    ++rows;
}

bool memmove_plot::run() {
    for(ptrdiff_t delta : deltas) {
        for(size_t n = 1; n <= SMALL_MAX; ++n)
            runtime("small", 0, delta, n);

        std::println("\tmemmove_plot: small delta {} done", delta);
    }

    for(ptrdiff_t delta : shift_deltas) {
        for(size_t n : sizes) {
            runtime("shift", 0,  delta, n);
            runtime("shift", 0, -delta, n);
        }

        std::println("\tmemmove_plot: shift delta +/-{} done", delta);
    }

    for(ptrdiff_t delta : align_deltas) {
        for(size_t soff : offsets)
            for(size_t n : sizes)
                runtime("align", soff, delta, n);

        std::println("\tmemmove_plot: align delta {} done", delta);
    }

    for(ptrdiff_t delta : deltas) {
        for(size_t n = LARGE_STEP; n <= LARGE_MAX; n += LARGE_STEP)
            runtime("large", 0, delta, n);

        std::println("\tmemmove_plot: large delta {} done", delta);
    }

    for(ptrdiff_t delta : deltas) {
        [&]<size_t... Is>(std::index_sequence<Is...>) {
            (constant<sizes[Is]>("const", 0, delta), ...);
        }(std::make_index_sequence<std::size(sizes)>{});

        std::println("\tmemmove_plot: const delta {} done", delta);
    }

    FILE*      file  = fopen(path, "w");
    const bool wrote = file && fwrite(csv.data(), 1, csv.size(), file) == csv.size();
    if(file)
        fclose(file);

    std::println("\tmemmove_plot: {} rows written to {}", rows, path);

    if(failCount)
        std::println("\tmemmove_plot: {} moves FAILED verification", failCount);

    return !failCount && wrote;
}

int main(int, char*[]) {
    asm volatile("" : : "r" (&shz_memmove_plot_pad));

    const bool ok = memmove_plot{}.run();
    std::println("memmove_plot: {}", ok? "PASSED" : "FAILED");
    return ok? 0 : 1;
}
