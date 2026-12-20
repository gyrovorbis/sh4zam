set(SHZ_MEMSET_PLOT_CHUNKS
    "run_small_const<0>()"
    "run_small_const<1>()"
    "run_small_const<2>()"
    "run_small_const<3>()"
    "run_small_const<4>()"
    "run_small_const<5>()"
    "run_small_const<6>()"
    "run_small_const<7>()"
    "run_typed_const<uint16_t>(const char*)"
    "run_typed_const<uint32_t>(const char*)"
    "run_typed_const<memset_a8>(const char*)"
    "run_align_const<0>(size_t)"
    "run_large_const<0>(size_t)")

set(INDEX 0)
foreach(CHUNK IN LISTS SHZ_MEMSET_PLOT_CHUNKS)
    set(CHUNK_SOURCE ${CMAKE_CURRENT_BINARY_DIR}/shz_memset_plot_chunk_${INDEX}.cpp)
    configure_file(shz_memset_plot_chunk.cpp.in ${CHUNK_SOURCE} @ONLY)
    list(APPEND SHZ_MEMSET_PLOT_CHUNK_SOURCES ${CHUNK_SOURCE})
    math(EXPR INDEX "${INDEX} + 1")
endforeach()

add_executable(Sh4zamMemsetPlot EXCLUDE_FROM_ALL
    shz_memset_plot.hpp
    shz_memset_plot_const.hpp
    ${SHZ_MEMSET_PLOT_CHUNK_SOURCES}
    shz_memset_plot_main.cpp
    shz_memset_plot_pad.cpp)

target_include_directories(Sh4zamMemsetPlot
    PRIVATE . .. ../.. ${CMAKE_CURRENT_BINARY_DIR})

target_link_libraries(Sh4zamMemsetPlot PRIVATE ${LIBS})

if(PLATFORM_DREAMCAST)
    kos_run_target(Sh4zamMemsetPlot run-sh4zam-memset-plot)
endif()

if(SHZ_DISABLE_BENCHMARKS)
    target_compile_definitions(Sh4zamMemsetPlot PRIVATE SHZ_DISABLE_BENCHMARKS)
endif()
