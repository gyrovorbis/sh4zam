cmake_minimum_required(VERSION 3.10)

project(Sh4zamTest
        VERSION     ${SHZ_VERSION}
        DESCRIPTION "Unit tests for SH4ZAM"
        LANGUAGES   C CXX ASM)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

add_subdirectory(libgimbal)

set(CGLM_SHARED OFF)
set(CGLM_STATIC ON)
add_subdirectory(cglm)

set(SHZ_MEMCPY_PLOT_SOURCES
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
    shz_memcpy_lz4_libc.c)

if(PLATFORM_DREAMCAST)
    list(APPEND SHZ_MEMCPY_PLOT_SOURCES shz_memcpy_lz4_fast.c)
endif()

set(SHZ_LZ4_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libgimbal/lib/lib/lz4/lib)

add_executable(Sh4zamTests
    ${SHZ_MEMCPY_PLOT_SOURCES}
    shz_test.c
    shz_test_scenario.c
    shz_test_scenario.h
    shz_test.hpp
    shz_complex_test_suite.cpp
    shz_scalar_test_suite.cpp
    shz_trig_test_suite.cpp
    shz_vector_test_suite.cpp
    shz_quat_test_suite.cpp
    shz_xmtrx_test_suite.cpp
    shz_matrix_test_suite.cpp
    shz_mem_test_suite.cpp)

target_include_directories(Sh4zamTests
    PRIVATE .. ${SHZ_LZ4_INCLUDE_DIR})

set(LIBS libGimbal sh4zam cglm)

if(PLATFORM_DREAMCAST)
    list(APPEND LIBS fastmem)
endif()

if(MINGW)
    list(APPEND LIBS stdc++exp)
endif()

target_link_libraries(Sh4zamTests PRIVATE ${LIBS})

add_executable(Sh4zamMemcpyPlot
    ${SHZ_MEMCPY_PLOT_SOURCES}
    shz_memcpy_plot_main.cpp
    shz_memcpy_plot_pad.cpp)

target_include_directories(Sh4zamMemcpyPlot
    PRIVATE .. ${CMAKE_CURRENT_BINARY_DIR} ${SHZ_LZ4_INCLUDE_DIR})

target_link_libraries(Sh4zamMemcpyPlot PRIVATE ${LIBS})

if(PLATFORM_DREAMCAST)
    include(kallistios REQUIRED)
    kos_run_target(Sh4zamTests run-sh4zam-tests)
    kos_run_target(Sh4zamMemcpyPlot run-sh4zam-memcpy-plot)
    file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/lto-cache)
    target_link_options(Sh4zamTests PRIVATE -flto-incremental=${CMAKE_CURRENT_BINARY_DIR}/lto-cache)
endif()

add_subdirectory(util)

option(SHZ_DISABLE_BENCHMARKS "Disable SH4ZAM test benchmarks" OFF)

if(SHZ_DISABLE_BENCHMARKS)
    target_compile_definitions(Sh4zamTests PRIVATE SHZ_DISABLE_BENCHMARKS)
    target_compile_definitions(Sh4zamMemcpyPlot PRIVATE SHZ_DISABLE_BENCHMARKS)
endif(SHZ_DISABLE_BENCHMARKS)

