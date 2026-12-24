# SH4ZAM splash screen: libsh4zam_splash.a for KallistiOS programs, and libsh4zam_splash_aicaflow.a, its sound,
# for programs that use AICAflow. Source your environ.sh first.
#
#   make                          libsh4zam_splash.a (KOS only; needs nothing but KOS and SH4ZAM's headers)
#   make aicaflow AICAFLOW_DIR=d  libsh4zam_splash_aicaflow.a, against the AICAflow checkout d
#   make DEBUG=1                  without -DNDEBUG: SH4ZAM's run-time checks on in the splash's code
#   make logo SA_SPLASH=f         remakes source/shz_splash_logo.h (python3; f is Sonic Adventure's
#                                 engine/dc/sh4zam_splash.c, or by default the header itself)
#   make sound-assets AICAFLOW_DIR=d [AICAFORGE_DIR=f]
#                                 remakes aicaflow/shz_splash_sound_assets.c and .h (a host C compiler and
#                                 AICAforge's sources, by default d's dependencies/AICAforge)

ifeq ($(origin KOS_BASE),undefined)
    $(error KOS_BASE path not set. Source your environ.sh script first!)
endif

KOS_WRAPPER ?= kos-cc
KOS_AR ?= sh-elf-ar
CFLAGS ?= -O2 -g -Wall -Wextra -Werror -std=gnu11
ifneq ($(DEBUG),1)
CFLAGS += -DNDEBUG
endif
INCLUDES := -Iinclude -I../include -Isource
BUILD := build
LIB := $(BUILD)/libsh4zam_splash.a
AICAFLOW_LIB := $(BUILD)/libsh4zam_splash_aicaflow.a
OBJS := $(BUILD)/shz_splash.o $(BUILD)/shz_splash_points.o
HEADERS := include/sh4zam/shz_splash.h source/shz_splash_logo.h source/shz_splash_points.h \
	$(wildcard ../include/sh4zam/*.h ../include/sh4zam/inline/*.h ../include/sh4zam/inline/*/*.h)

all: $(LIB)

$(LIB): $(OBJS)
	@$(RM) $@
	$(KOS_AR) rcs $@ $(OBJS)

$(BUILD)/%.o: source/%.c $(HEADERS)
	@mkdir -p $(BUILD)
	$(KOS_WRAPPER) $(CFLAGS) $(INCLUDES) -c $< -o $@

# The sound, only against AICAflow.
AICAFLOW_INCLUDES = -I$(AICAFLOW_DIR)/driver/sh4/include -I$(AICAFLOW_DIR)/driver/include \
	-I$(AICAFLOW_DIR)/driver/format/include
AICAFLOW_OBJS := $(BUILD)/shz_splash_aicaflow.o $(BUILD)/shz_splash_sound_assets.o

aicaflow: $(LIB) $(AICAFLOW_LIB)

$(AICAFLOW_LIB): $(AICAFLOW_OBJS)
	@$(RM) $@
	$(KOS_AR) rcs $@ $(AICAFLOW_OBJS)

$(BUILD)/shz_splash_aicaflow.o $(BUILD)/shz_splash_sound_assets.o: $(BUILD)/%.o: aicaflow/%.c \
		include/sh4zam/shz_splash_aicaflow.h include/sh4zam/shz_splash.h aicaflow/shz_splash_sound_assets.h
	@test -n "$(AICAFLOW_DIR)" || { echo "Set AICAFLOW_DIR to an AICAflow checkout." >&2; exit 1; }
	@mkdir -p $(BUILD)
	$(KOS_WRAPPER) $(CFLAGS) $(INCLUDES) $(AICAFLOW_INCLUDES) -Iaicaflow -c $< -o $@

# The generated files.
SA_SPLASH ?= source/shz_splash_logo.h
logo:
	python3 tools/shz_splash_logo.py $(SA_SPLASH) source/shz_splash_logo.h

AICAFORGE_DIR ?= $(AICAFLOW_DIR)/dependencies/AICAforge
HOST_CC ?= cc
HOST_BUILD := $(BUILD)/host
sound-assets:
	@test -f "$(AICAFORGE_DIR)/src/afx_compile_c.c" || \
		{ echo "Set AICAFLOW_DIR (with its dependencies fetched) or AICAFORGE_DIR." >&2; exit 1; }
	@mkdir -p $(HOST_BUILD)
	$(HOST_CC) -std=c11 -O2 -Wall -Wextra -Werror -I$(AICAFLOW_DIR)/driver/format/include -I$(AICAFORGE_DIR)/src \
		tools/shz_splash_sound.c $(AICAFORGE_DIR)/src/afx_compile_c.c $(AICAFORGE_DIR)/src/afx_sample_c.c \
		$(AICAFORGE_DIR)/src/afx_ya2beam.c $(AICAFLOW_DIR)/driver/format/src/codec.c -lm -o $(HOST_BUILD)/shz_splash_sound
	$(HOST_BUILD)/shz_splash_sound aicaflow/shz_splash_sound_assets.c aicaflow/shz_splash_sound_assets.h \
		$(HOST_BUILD)/shz_splash_sound.wav

clean:
	rm -rf $(BUILD)

.PHONY: all aicaflow logo sound-assets clean
