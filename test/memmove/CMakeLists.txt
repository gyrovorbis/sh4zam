add_executable(Sh4zamMemmovePlot EXCLUDE_FROM_ALL
    shz_memmove_plot.hpp
    shz_memmove_plot_main.cpp
    shz_memmove_plot_pad.cpp)

target_include_directories(Sh4zamMemmovePlot
    PRIVATE . .. ../.. ${CMAKE_CURRENT_BINARY_DIR})

target_link_libraries(Sh4zamMemmovePlot PRIVATE ${LIBS})

if(PLATFORM_DREAMCAST)
    kos_run_target(Sh4zamMemmovePlot run-sh4zam-memmove-plot)
endif()

if(SHZ_DISABLE_BENCHMARKS)
    target_compile_definitions(Sh4zamMemmovePlot PRIVATE SHZ_DISABLE_BENCHMARKS)
endif()
