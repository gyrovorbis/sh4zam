# SH4ZAM!
#
# KallistiOS-Compatible Makefile
# Copyright (C) 2025, 2026 Falco Girgis
#
# Top-level Makefile for use within the KallistiOS
# build environment. You should have already sourced
# your 'environ.sh' file, initializing KOS paths and vars.
#

# Ensure we're working within the KOS environment.
ifeq ($(origin KOS_BASE),undefined)
    $(error KOS_BASE path not set. Source your environ.sh script first!)
endif

# CMake artifact directory
CMAKE_BUILD_DIR := build

SHZ_SAVE_TEMPS ?= off
SHZ_BACKEND ?= SH4

################# PUBLIC RULES ##################

# Builds static library only.
lib: $(CMAKE_BUILD_DIR)/libsh4zam.a

# Builds unit test binary.
tests: $(CMAKE_BUILD_DIR)/test/Sh4zamTests.elf

# Builds library + unit test binary.
all: lib tests

# Runs unit tests using KOS's default loader.
run: tests
	${KOS_LOADER} $(CMAKE_BUILD_DIR)/test/Sh4zamTests.elf -f

# Rebuilds and reruns unit tests with KOS's default loader.
rerun: clean run

# Runs unit tests with flycast.
flycast: tests
	flycast $(CMAKE_BUILD_DIR)/test/Sh4zamTests.elf

# Builds, runs, and plots the memcpy benchmarks on a Dreamcast.
memcpy-bench:
	./test/memcpy/shz_memcpy_bench.sh

# Builds, runs, and plots the memset benchmarks on a Dreamcast.
memset-bench:
	./test/memset/shz_memset_bench.sh

# Builds, runs, and plots the memmove benchmarks on a Dreamcast.
memmove-bench:
	./test/memmove/shz_memmove_bench.sh

# Installs the static library as a KOS port.
install: lib
	-ln -sf $(CURDIR)/$(CMAKE_BUILD_DIR)/libsh4zam.a $(KOS_PORTS)/lib/libsh4zam.a
	rm -rf $(KOS_PORTS)/include/sh4zam
	-ln -sf $(CURDIR)/include/sh4zam $(KOS_PORTS)/include/sh4zam
	-ln -sf $(CURDIR)/$(CMAKE_BUILD_DIR)/libsh4zam.a $(KOS_BASE)/sysroot/dreamcast/lib/libsh4zam.a
	rm -rf $(KOS_BASE)/sysroot/dreamcast/include/sh4zam
	-ln -sf $(CURDIR)/include/sh4zam $(KOS_BASE)/sysroot/dreamcast/include/sh4zam

# Uninstalls the static library from KOS addons.
uninstall:
	rm -f $(KOS_PORTS)/lib/libsh4zam.a
	rm -f $(KOS_PORTS)/include/sh4zam

# Reinstalls the static library as a KOS addon.
reinstall: uninstall install

# Deletes all build artifacts.
clean:
	-rm -rf $(CMAKE_BUILD_DIR)
	-rm -rf build-sw

# Cleans artifacts then rebuilds static library.
rebuild: clean lib

################# NON-DREAMCAST RULES #################

# Rebuild + runs SW-based unit test for sanity testing
check-sw:
	rm -rf build-sw
	mkdir build-sw
	cd build-sw
	cmake -DSHZ_ENABLE_TESTS=on -G "Ninja" -S . -B build-sw
	ninja -C build-sw
	build-sw/test/Sh4zamTests

# Regenerates Doxygen documentation and opens in the browser.
docs:
	-rm -rf doc/html
	-rm -rf doc/latex
	cd doc && doxygen
	open doc/html/index.html

# Regenerates the GitHub pages website and opens in the browser.
site:
	./doc/site/run.sh --build

# Measures every benchmark on a Dreamcast and updates the website with the results.
# Run for each release: make site-benchmarks VERSION=v1.2.3
site-benchmarks:
	./doc/site/update-benchmarks.sh $(VERSION)

# Prepares a release: updates the version everywhere, reruns every benchmark on a
# Dreamcast, regenerates and checks the website, then commits and tags. Doesn't push.
# make release VERSION=v1.2.3
release:
	./util/release.sh $(VERSION)

# Updates the git repository to the latest.
update:
	git checkout master
	git pull origin master

################# PRIVATE RULES #################

# CMake-generated Makefile.
$(CMAKE_BUILD_DIR)/Makefile: CMakeLists.txt
	kos-cmake -S $(<D) -DSHZ_ENABLE_TESTS=on -DSHZ_BACKEND=${SHZ_BACKEND} -DSHZ_SAVE_TEMPS=$(SHZ_SAVE_TEMPS) -B $(@D)

# Statically linked library artifact.
.PHONY: $(CMAKE_BUILD_DIR)/libsh4zam.a
$(CMAKE_BUILD_DIR)/libsh4zam.a: $(CMAKE_BUILD_DIR)/Makefile
	$(MAKE) -C $(@D) sh4zam

# Unit test binary artifact.
.PHONY: $(CMAKE_BUILD_DIR)/test/Sh4zamTests.elf
$(CMAKE_BUILD_DIR)/test/Sh4zamTests.elf: $(CMAKE_BUILD_DIR)/Makefile
	$(MAKE) -C $(@D) Sh4zamTests