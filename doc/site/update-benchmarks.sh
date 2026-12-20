#!/bin/bash
# Measures every benchmark on the site on a Dreamcast, then updates and checks the site:
#   ./update-benchmarks.sh            version comes from git describe
#   ./update-benchmarks.sh v1.2.3     version to show on the pages
#   ./update-benchmarks.sh --check    only check that everything it needs is there
# Same as `make site-benchmarks [VERSION=v1.2.3]`. The site's data is only replaced once
# every measurement has succeeded.
set -eo pipefail

die() { echo "update-benchmarks: $1" >&2; exit 1; }

CHECK=
case $1 in
    --check)   CHECK=1; shift ;;
    -h|--help) sed -n '2,7s/^# \{0,1\}//p' "$0"; exit 0 ;;
    -*)        die "unknown option: $1" ;;
esac

SITE=$(cd "$(dirname "$0")" && pwd)
ROOT=$(cd "$SITE/../.." && pwd)
BUILD=build-bench/site
LOG=$ROOT/$BUILD.log
MEMCPY=$ROOT/build-bench/memcpy_bench/latest
MEMSET=$ROOT/build-bench/memset_bench/latest
MEMMOVE=$ROOT/build-bench/memmove_bench/latest
HANG_SECS=${HANG_SECS:-60}
cd "$ROOT"

[ -n "$KOS_ENV" ] || die "set KOS_ENV to your KOS environ.sh"
[ -f "$KOS_ENV" ] || die "no such file: $KOS_ENV"
command -v npm >/dev/null || die "Node.js 20 or newer is needed, see doc/site/README.md"
[ -n "$DC_IP" ] || die "set DC_IP to the Dreamcast's address"
python3 -c 'import numpy, pandas, matplotlib' 2>/dev/null || die "the charts need python3 with numpy, pandas and matplotlib"
set +e
source "$KOS_ENV" >/dev/null 2>&1
set -e
[ -n "$KOS_LOADER" ] || die "$KOS_ENV did not set KOS_LOADER"
[ -z "$CHECK" ] || exit 0

VERSION=$1
if [ -z "$VERSION" ]; then
    VERSION=$(git describe --tags)
    git diff --quiet HEAD -- include source || VERSION=$VERSION-dirty
fi
TOOLCHAIN="GCC $("$KOS_CC" --version | sed -nE '1s/^[^)]*\) ([^[]*[^[ ]).*$/\1/p')"

flags() {
    local f opt= out=
    for f in $KOS_CFLAGS $(sed -n 's/^CXX_FLAGS = //p' "$1"); do
        case $f in
            -O*) opt=$f ;;
            -flto*) [ "$2" = nolto ] || out="$out $f" ;;
            -m4*|-ml|-mlra|-mfsrra|-mfsca|-ffast-math|-fipa-pta|-ffp-contract=*) out="$out $f" ;;
        esac
    done
    echo "$opt$out"
}

run_tests() {
    local pid size last=0 idle=0
    set -m
    make CMAKE_BUILD_DIR="$BUILD" run > "$LOG" 2>&1 &
    pid=$!
    set +m
    trap 'kill -- -$pid 2>/dev/null' EXIT
    while kill -0 $pid 2>/dev/null; do
        sleep 1
        size=$(wc -c < "$LOG")
        if [ "$size" = "$last" ]; then idle=$((idle+1)); else idle=0; last=$size; fi
        if [ $idle -ge "$HANG_SECS" ]; then
            kill -- -$pid 2>/dev/null || true
            die "no output from the tests for ${HANG_SECS}s, reset the Dreamcast and try again (see $LOG)"
        fi
    done
    trap - EXIT
    wait $pid || true
    grep -aq 'Test Case Totals' "$LOG" || die "the tests did not finish (see $LOG)"
    if grep -aqE '[1-9][0-9]* failed' "$LOG"; then
        grep -aE '[1-9][0-9]* failed' "$LOG"
        [ -n "$ALLOW_FAILURES" ] || die "tests failed (see $LOG), set ALLOW_FAILURES=1 to publish anyway"
    fi
}

echo "SH4ZAM $VERSION, $TOOLCHAIN"

echo "== preparing the site"
cd "$SITE"
if [ ! -d node_modules ] || [ package-lock.json -nt node_modules/.package-lock.json ]; then npm ci; fi
npm run --silent gen
cd "$ROOT"

echo "== building the tests"
rm -rf "$BUILD"
mkdir -p "$(dirname "$BUILD")"
make -j"$(getconf _NPROCESSORS_ONLN)" CMAKE_BUILD_DIR="$BUILD" tests > "$LOG" 2>&1 || { tail -20 "$LOG"; die "the tests did not build (see $LOG)"; }

echo "== memcpy benchmarks"
env -u STAGE -u BUILD_DIR -u OUT_DIR ./test/memcpy/shz_memcpy_bench.sh

echo "== memset benchmarks"
env -u STAGE -u BUILD_DIR -u OUT_DIR ./test/memset/shz_memset_bench.sh

echo "== memmove benchmarks"
env -u STAGE -u BUILD_DIR -u OUT_DIR ./test/memmove/shz_memmove_bench.sh

echo "== all other benchmarks"
run_tests

echo "== updating the site"
cd "$SITE"
node scripts/gen-benchmarks.mjs import "$LOG" "$VERSION" "$TOOLCHAIN" "$(flags "$ROOT/$BUILD/test/CMakeFiles/Sh4zamTests.dir/flags.make")"
node scripts/gen-benchmarks.mjs import-memcpy "$MEMCPY" "$VERSION" "$TOOLCHAIN" "$(flags "$ROOT/build-bench/pad_0/test/memcpy/CMakeFiles/Sh4zamMemcpyPlot.dir/flags.make" nolto)"
node scripts/gen-benchmarks.mjs import-memset "$MEMSET" "$VERSION" "$TOOLCHAIN" "$(flags "$ROOT/build-bench/pad_0/test/memset/CMakeFiles/Sh4zamMemsetPlot.dir/flags.make" nolto)"
node scripts/gen-benchmarks.mjs import-memmove "$MEMMOVE" "$VERSION" "$TOOLCHAIN" "$(flags "$ROOT/build-bench/pad_0/test/memmove/CMakeFiles/Sh4zamMemmovePlot.dir/flags.make" nolto)"
npm run --silent build > "$ROOT/$BUILD-npm.log" 2>&1 || { tail -20 "$ROOT/$BUILD-npm.log"; die "the site did not build"; }
npm run --silent check

echo
echo "Done. Review with doc/site/run.sh, then commit:"
echo "  doc/site/src/data/benchmarks.json"
echo "  doc/site/src/data/benchmarks-memcpy.json"
echo "  doc/site/src/data/benchmarks-memset.json"
echo "  doc/site/src/data/benchmarks-memmove.json"
echo "  doc/site/public/benchmarks/"
