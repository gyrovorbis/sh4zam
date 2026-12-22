# The SH4ZAM splash screen, libsh4zam_splash.a: KallistiOS only. Turn it on with -DSHZ_ENABLE_SPLASH=on.
# Its sound, libsh4zam_splash_aicaflow.a, builds too when SHZ_SPLASH_AICAFLOW_DIR names an AICAflow checkout.

add_library(sh4zam_splash STATIC
            source/shz_splash.c
            source/shz_splash_points.c)

target_include_directories(sh4zam_splash
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        source)

target_link_libraries(sh4zam_splash PUBLIC sh4zam)

install(TARGETS sh4zam_splash)
install(FILES include/sh4zam/shz_splash.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/sh4zam)

set(SHZ_SPLASH_AICAFLOW_DIR "" CACHE PATH "AICAflow checkout to build the splash's sound against.")

if(SHZ_SPLASH_AICAFLOW_DIR)
    add_library(sh4zam_splash_aicaflow STATIC
                aicaflow/shz_splash_aicaflow.c
                aicaflow/shz_splash_sound_assets.c)

    target_include_directories(sh4zam_splash_aicaflow
        PUBLIC
            ${SHZ_SPLASH_AICAFLOW_DIR}/driver/sh4/include
            ${SHZ_SPLASH_AICAFLOW_DIR}/driver/include
            ${SHZ_SPLASH_AICAFLOW_DIR}/driver/format/include
        PRIVATE
            aicaflow)

    target_link_libraries(sh4zam_splash_aicaflow PUBLIC sh4zam_splash)

    install(TARGETS sh4zam_splash_aicaflow)
    install(FILES include/sh4zam/shz_splash_aicaflow.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/sh4zam)
endif()
