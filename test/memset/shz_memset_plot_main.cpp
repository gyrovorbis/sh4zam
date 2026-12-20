#include "shz_memset_plot.hpp"

void shz_memset_plot_pad();

void memset_plot::verify(const sample& s, const void* returned) {
    bool ok = returned == dstbuf + PAD + s.doff;

    for(size_t i = 0; i < BUF; ++i) {
        const bool inside = i >= PAD + s.doff && i < PAD + s.doff + s.bytes;
        if(dstbuf[i] != uint8_t(inside? s.value : POISON))
            ok = false;
    }

    if(!ok && ++failCount <= 8)
        std::println("FAIL {} {} (size {}, value {}) dst+{} n={}",
                     s.workload, s.func, s.sizeArgs, s.valueArgs, s.doff, s.bytes);
}

void memset_plot::emit(const sample& s, uint64_t uncached, uint64_t cached) {
    csv += std::format("{},{},{},{},{},{},{},{},{}\n", s.workload, s.func, s.sizeArgs, s.valueArgs,
                       s.doff, s.bytes, uncached, cached, unit);
    ++rows;
}

bool memset_plot::run() {
    auto typed = [&]<typename T>(const char* workload) {
        for(size_t n = 1; n <= TYPED_MAX; ++n)
            runtime<T>(workload, 0, n);

        run_typed_const<T>(workload);
        std::println("\tmemset_plot: {} done", workload);
    };

    typed.operator()<uint16_t>("typed_u16");
    typed.operator()<uint32_t>("typed_u32");
    typed.operator()<memset_a8>("typed_a8");

    for(size_t n = 1; n <= SMALL_MAX; ++n) {
        runtime("small", 0, n);
        if(!(n % 32))
            std::println("\tmemset_plot: small runtime {}/{}", n, SMALL_MAX);
    }

    [&]<size_t... Is>(std::index_sequence<Is...>) {
        ((run_small_const<Is>(),
          std::println("\tmemset_plot: small const {}/{}", (Is + 1) * SMALL_CHUNK, SMALL_MAX)), ...);
    }(std::make_index_sequence<SMALL_MAX / SMALL_CHUNK>{});

    for(size_t doff : offsets) {
        for(size_t n : align_sizes)
            runtime("align", doff, n);

        run_align_const<0>(doff);
        std::println("\tmemset_plot: align dst+{} done", doff);
    }

    for(size_t doff : large_offsets) {
        for(size_t n = LARGE_STEP; n <= LARGE_MAX; n += LARGE_STEP)
            runtime("large", doff, n);

        run_large_const<0>(doff);
        std::println("\tmemset_plot: large dst+{} done", doff);
    }

    FILE*      file  = fopen(path, "w");
    const bool wrote = file && fwrite(csv.data(), 1, csv.size(), file) == csv.size();
    if(file)
        fclose(file);

    std::println("\tmemset_plot: {} rows written to {}", rows, path);

    if(failCount)
        std::println("\tmemset_plot: {} fills FAILED verification", failCount);

    return !failCount && wrote;
}

int main(int, char*[]) {
    asm volatile("" : : "r" (&shz_memset_plot_pad));

    const bool ok = memset_plot{}.run();
    std::println("memset_plot: {}", ok? "PASSED" : "FAILED");
    return ok? 0 : 1;
}
