# SH4ZAM's splash screen on its own: a plain KOS program that plays it and exits. It first builds SH4ZAM and the
# splash from this repository, with CMake (SHZ_ENABLE_SPLASH), into build/.
#
#   make                            silent
#   make AICAFLOW_DIR=/abs/path     with the sound, against that AICAflow checkout (its firmware and host library)
#   make run                        runs it with KOS's loader

TARGET = splash.elf
OBJS = splash.o
SHZ_ROOT := ../..

KOS_CFLAGS += -std=gnu23 -O2 -DNDEBUG -I$(SHZ_ROOT)/include -I$(SHZ_ROOT)/splash/include
SPLASH_LIBS := build/splash/libsh4zam_splash.a
SHZ_LIB := build/libsh4zam.a
CMAKE_FLAGS := -DSHZ_ENABLE_SPLASH=on -DCMAKE_BUILD_TYPE=Release
SPLASH_TARGETS := sh4zam sh4zam_splash

ifneq ($(AICAFLOW_DIR),)
KOS_CFLAGS += -DSHZ_SPLASH_EXAMPLE_AICAFLOW --embed-dir=$(AICAFLOW_DIR)/firmware \
              -I$(AICAFLOW_DIR)/driver/sh4/include -I$(AICAFLOW_DIR)/driver/include \
              -I$(AICAFLOW_DIR)/driver/format/include
SPLASH_LIBS := build/splash/libsh4zam_splash_aicaflow.a $(SPLASH_LIBS)
AICAFLOW_LIB := $(AICAFLOW_DIR)/driver/sh4/libaicaflow_host.a
CMAKE_FLAGS += -DSHZ_SPLASH_AICAFLOW_DIR=$(AICAFLOW_DIR)
SPLASH_TARGETS += sh4zam_splash_aicaflow
endif

all: rm-elf $(TARGET)

include $(KOS_BASE)/Makefile.rules

clean: rm-elf
	-rm -f $(OBJS)
	-rm -rf build

rm-elf:
	-rm -f $(TARGET)

splash.o: libs

libs:
	kos-cmake -S $(SHZ_ROOT) -B build $(CMAKE_FLAGS)
	$(MAKE) -C build $(SPLASH_TARGETS)
ifneq ($(AICAFLOW_DIR),)
	$(MAKE) -C $(AICAFLOW_DIR)/driver/sh4
endif

# The splash's sound before the splash, the splash before SH4ZAM, AICAflow's host library last.
$(TARGET): $(OBJS) libs
	kos-cc -o $(TARGET) $(OBJS) $(SPLASH_LIBS) $(SHZ_LIB) $(AICAFLOW_LIB) -lm

run: $(TARGET)
	$(KOS_LOADER) $(TARGET)

.PHONY: libs
