set(SHZ_LZ4_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../libgimbal/lib/lib/lz4/lib)

if(PLATFORM_DREAMCAST)
    set(SHZ_LZ4_FAST_SOURCE shz_memcpy_lz4_fast.c)
endif()

add_executable(Sh4zamMemcpyPlot EXCLUDE_FROM_ALL
    shz_memcpy_plot.hpp
    shz_memcpy_plot_typed.cpp
    shz_memcpy_plot_small_0.cpp
    shz_memcpy_plot_small_1.cpp
    shz_memcpy_plot_small_2.cpp
    shz_memcpy_plot_small_3.cpp
    shz_memcpy_plot_large.cpp
    shz_memcpy_plot_lz4.cpp
    shz_memcpy_lz4.h
    shz_memcpy_lz4_shz.c
    shz_memcpy_lz4_libc.c
    ${SHZ_LZ4_FAST_SOURCE}
    shz_memcpy_plot_main.cpp
    shz_memcpy_plot_pad.cpp)

target_include_directories(Sh4zamMemcpyPlot
    PRIVATE .. ../.. ${CMAKE_CURRENT_BINARY_DIR} ${SHZ_LZ4_INCLUDE_DIR})

target_link_libraries(Sh4zamMemcpyPlot PRIVATE ${LIBS})

if(PLATFORM_DREAMCAST)
    kos_run_target(Sh4zamMemcpyPlot run-sh4zam-memcpy-plot)
endif()

if(SHZ_DISABLE_BENCHMARKS)
    target_compile_definitions(Sh4zamMemcpyPlot PRIVATE SHZ_DISABLE_BENCHMARKS)
endif()
