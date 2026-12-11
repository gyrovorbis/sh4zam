#!/bin/sh
# Checks the compiler's default, -mfpvec, -mno-fpvec, -mfpext and -mno-fpext
# builds at -O0 and -O2.
set -eu

: "${IE64_SDK:?Set IE64_SDK to the IE64 SDK directory}"
: "${IE64_ENGINE:?Set IE64_ENGINE to the headless engine}"

script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
worktree=$(CDPATH= cd -- "$script_dir/../../.." && pwd)
sdk=$(realpath "$IE64_SDK")
engine=$(realpath "$IE64_ENGINE")
cd "$worktree"

work=$(mktemp -d "${TMPDIR:-/tmp}/shz-fpvec.XXXXXXXX")
trap 'rm -rf -- "$work"' 0
trap 'exit 1' HUP INT TERM

run_both() {
    sh test/ie64/run_guest.sh "$@"
    sh test/ie64/run_guest.sh "$@" -nojit
}

for opt in -O0 -O2; do
    build="$work/build${opt}"
    fpvec_make() {
        make -f Makefile.ie64 IE64_SDK="$sdk" IE64_ENGINE="$engine" BUILD="$build" OPT="$opt" "$@"
    }
    # With the compiler's default, the scan follows the detected setting.
    fpvec_make EXTRA_CFLAGS= check
    # Every fixture must pass with the instructions, and the scan must find both.
    fpvec_make EXTRA_CFLAGS=-mfpvec FPVEC_EXPECT=present check
    # -mno-fpvec in the same directory must rebuild every object.
    fpvec_make EXTRA_CFLAGS=-mno-fpvec FPVEC_EXPECT=absent check
    fpvec_make EXTRA_CFLAGS=-mfpext FPEXT_EXPECT=present check
    fpvec_make EXTRA_CFLAGS=-mno-fpext FPEXT_EXPECT=absent check
    # The vector routines, with and without the instructions, against a
    # reference that sums in the software order.
    for fpvec in -mfpvec -mno-fpvec; do
        fpvec_make EXTRA_CFLAGS=$fpvec CHECK_SRC=test/ie64/fpvec/fpvec_check.c \
            'CHECK_NAMES=fpvec_check fpvec_check_fail' \
            CHECK_CPPFLAGS_fpvec_check_fail=-DSHZ_FX_EXPECT_FAIL \
            "$build/fpvec_check.ie64" "$build/fpvec_check_fail.ie64"
        run_both "$engine" "$build/fpvec_check.ie64" 73
        run_both "$engine" "$build/fpvec_check_fail.ie64" 74
    done
done
echo "FIPR, FTRV and FP extension checks passed"
