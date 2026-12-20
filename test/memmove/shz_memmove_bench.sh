#!/bin/bash
set -eo pipefail

usage() {
    cat <<USAGE
usage: $0 [options] [tag] [pad...]

Builds the memmove benchmark in several code layouts, runs each one on a Dreamcast,
then writes the combined results and plots to <build dir>/memmove_bench/<tag>/.
Defaults: tag=latest, pads=0 2080 4160 6240

options:
  -e, --env <file>     KOS environ.sh to source (default: \$KOS_ENV)
  -i, --ip <address>   Dreamcast IP address (default: \$DC_IP)
  -l, --loader <cmd>   run "<cmd> <elf>" instead of dc-tool-ip, no IP needed. It has to
                       map /pc to the current directory, as in:
                       -l "dc-tool-ser -t /dev/ttyUSB0 -m . -x"
  -h, --help           show this help

environment:
  STAGE      all, build or run (default: all)
  BUILD_DIR  build directory, relative to the repo (default: build-bench)
  OUT_DIR    output directory (default: \$BUILD_DIR/memmove_bench/<tag>)
  JOBS       total compile jobs (default: number of cores)
  HANG_SECS  seconds without output before a run is killed (default: 60)

requirements:
  KallistiOS with libfastmem from kos-ports, the repo's git submodules,
  and python3 with numpy, pandas and matplotlib
USAGE
}

die() { echo "$0: $1" >&2; exit 1; }

ENV_SH=$KOS_ENV
LOADER=
while [ $# -gt 0 ]; do
    case $1 in
        -h|--help)   usage; exit 0 ;;
        -e|--env)    [ -n "$2" ] || die "$1 needs a path"; ENV_SH=$2; shift 2 ;;
        -i|--ip)     [ -n "$2" ] || die "$1 needs an address"; export DC_IP=$2; shift 2 ;;
        -l|--loader) [ -n "$2" ] || die "$1 needs a command"; LOADER=$2; shift 2 ;;
        -*)          usage >&2; exit 1 ;;
        *)           break ;;
    esac
done

TAG=${1:-latest}; shift || true
PADS=("$@"); [ ${#PADS[@]} -eq 0 ] && PADS=(0 2080 4160 6240)
for P in "${PADS[@]}"; do
    case $P in *[!0-9]*|'') die "pad must be a number: $P" ;; esac
done

ROOT=$(cd "$(dirname "$0")/../.." && pwd)
BASE=$ROOT/${BUILD_DIR:-build-bench}
HANG_SECS=${HANG_SECS:-60}
STAGE=${STAGE:-all}
case $STAGE in all|build|run) ;; *) die "STAGE must be all, build or run" ;; esac

cores() { nproc 2>/dev/null || getconf _NPROCESSORS_ONLN 2>/dev/null || echo 4; }
JOBS=$(( ${JOBS:-$(cores)} / ${#PADS[@]} ))
[ "$JOBS" -ge 1 ] || JOBS=1

[ -n "$ENV_SH" ] || die "no KOS environment: pass -e <environ.sh> or set KOS_ENV"
[ -f "$ENV_SH" ] || die "no such file: $ENV_SH"
ENV_SH=$(cd "$(dirname "$ENV_SH")" && pwd)/$(basename "$ENV_SH")

set +e
source "$ENV_SH" >/dev/null 2>&1
set -e
[ -n "$KOS_BASE" ] || die "$ENV_SH did not set KOS_BASE"
export KOS_CFLAGS=$(echo "$KOS_CFLAGS" | sed -E 's/(^|[[:space:]])-(flto[^[:space:]]*|ffat-lto-objects)/\1/g')

if [ "$STAGE" != run ]; then
    command -v kos-cmake >/dev/null || die "kos-cmake not found, check $ENV_SH"
    for F in test/libgimbal/CMakeLists.txt test/cglm/CMakeLists.txt; do
        [ -f "$ROOT/$F" ] || die "missing $F, run: git submodule update --init --recursive"
    done
    echo 'int main(int argc, char** argv) { return 0; }' | kos-cc -x c - -lfastmem -o /dev/null >/dev/null 2>&1 ||
        die "can't link with libfastmem, install it from kos-ports"
fi

if [ "$STAGE" != build ]; then
    python3 -c 'import numpy, pandas, matplotlib' 2>/dev/null ||
        die "the plots need python3 with numpy, pandas and matplotlib"
    if [ -z "$LOADER" ]; then
        [ -n "$DC_IP" ] || die "no Dreamcast IP: pass -i <ip>, set DC_IP or use -l <loader>"
        DC_TOOL=$DC_TOOLS_BASE/dc-tool-ip
        [ -x "$DC_TOOL" ] || DC_TOOL=$(command -v dc-tool-ip) || die "dc-tool-ip not found, use -l <loader>"
    fi
fi

mkdir -p "${OUT_DIR:-$BASE/memmove_bench/$TAG}"
OUT=$(cd "${OUT_DIR:-$BASE/memmove_bench/$TAG}" && pwd)

toolchain() {
    echo "$KOS_BASE|$KOS_PORTS|$KOS_CC|$KOS_CFLAGS|$KOS_CPPFLAGS|$KOS_LDFLAGS"
    "$KOS_CC" --version 2>/dev/null | head -1
}

build_pad() {
    local P=$1 PH=$2 B=$BASE/pad_$P
    if [ -f "$B/CMakeCache.txt" ] && [ "$(cat "$B/toolchain.txt" 2>/dev/null)" != "$TOOLCHAIN" ]; then
        echo "pad=$P: toolchain or flags changed, rebuilding from scratch"
        rm -rf "$B"
    fi
    kos-cmake -S "$ROOT" -B "$B" -DCMAKE_BUILD_TYPE=Release -DSHZ_ENABLE_TESTS=on \
              -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF > "$OUT/configure_$P.log" 2>&1 || return 1
    echo "$TOOLCHAIN" > "$B/toolchain.txt"
    local INC=$B/test/memmove/shz_memmove_plot_pad.inc
    local WANT=$(printf '#define SHZ_MEMMOVE_PLOT_PAD %s\n#define BENCHMARK_LINE_PHASE %s' "$P" "$PH")
    [ "$(cat "$INC" 2>/dev/null)" = "$WANT" ] || echo "$WANT" > "$INC"
    make -C "$B" -j"$JOBS" Sh4zamMemmovePlot > "$OUT/build_$P.log" 2>&1 || return 1
    cp "$B/test/memmove/Sh4zamMemmovePlot.elf" "$OUT/pad_$P.elf"
}

if [ "$STAGE" != run ]; then
    TOOLCHAIN=$(toolchain)
    echo "building pads ${PADS[*]} in parallel, $JOBS jobs each"
    pids=()
    for i in "${!PADS[@]}"; do
        P=${PADS[$i]}
        rm -f "$OUT/pad_$P.elf"
        build_pad "$P" $(( (i * 8) % 32 )) &
        pids+=($!)
    done
    fail=0
    for i in "${!pids[@]}"; do
        if ! wait "${pids[$i]}"; then
            P=${PADS[$i]}
            echo "BUILD FAILED pad=$P"; grep -a -A3 error "$OUT/build_$P.log" "$OUT/configure_$P.log" 2>/dev/null | head -20
            fail=1
        fi
    done
    [ $fail -eq 0 ] || exit 1
fi
[ "$STAGE" = build ] && { echo "built: $OUT"; exit 0; }

ping_dc() {
    if [ "$(uname)" = Darwin ]; then ping -c1 -W1000 "$DC_IP"; else ping -c1 -W1 "$DC_IP"; fi >/dev/null 2>&1
}

wait_dc() {
    ping_dc && return 0
    if command -v dc-power >/dev/null; then
        dc-power on >/dev/null 2>&1 || true
    else
        echo "no answer from $DC_IP, turn on the Dreamcast and start dcload-ip"
    fi
    for _ in $(seq 60); do ping_dc && return 0; sleep 1; done
    echo "no answer from $DC_IP after 60s"
    return 1
}

run_elf() {
    local elf=$1 log=$2
    if [ -n "$LOADER" ]; then
        $LOADER "$elf" > "$log" 2>&1 &
    else
        wait_dc || return 1
        "$DC_TOOL" -m . -t "$DC_IP" -x "$elf" > "$log" 2>&1 &
    fi
    local pid=$! last=0 idle=0 sz
    while kill -0 $pid 2>/dev/null; do
        sleep 1
        sz=$(wc -c < "$log")
        if [ "$sz" = "$last" ]; then idle=$((idle+1)); else idle=0; last=$sz; fi
        if [ "$(grep -c CMD_DONEBIN "$log")" -gt 2 ]; then echo "UPLOAD WEDGED"; break; fi
        if [ $idle -ge "$HANG_SECS" ]; then echo "HANG: no output for ${HANG_SECS}s"; break; fi
    done
    if kill -0 $pid 2>/dev/null; then
        pkill -P $pid 2>/dev/null || true
        kill $pid 2>/dev/null || true
        if command -v dc-reboot >/dev/null; then
            dc-reboot >/dev/null 2>&1 || true
        else
            echo "reset the Dreamcast before trying again"
        fi
        tail -15 "$log"
        return 1
    fi
    wait $pid
}

cd "$OUT"
for P in "${PADS[@]}"; do
    [ -f "pad_$P.elf" ] || die "missing $OUT/pad_$P.elf, build it first"
done
for P in "${PADS[@]}"; do
    echo "running pad=$P"
    rm -f shz_memmove.csv
    run_elf "$OUT/pad_$P.elf" "$OUT/run_$P.log" || { echo "RUN FAILED pad=$P (see $OUT/run_$P.log)"; exit 1; }
    grep -aq "memmove_plot: PASSED" "run_$P.log" || { echo "RUN FAILED pad=$P (see $OUT/run_$P.log)"; exit 1; }
    mv shz_memmove.csv "pad_$P.csv"
done

python3 - "$OUT" "${PADS[@]}" <<'PY'
import sys, pandas as pd
out, pads = sys.argv[1], sys.argv[2:]
k = ["workload", "function", "size_args", "src_offset", "delta", "bytes"]
cat = pd.concat([pd.read_csv(f"{out}/pad_{p}.csv") for p in pads])
med = cat.groupby(k, sort=False).agg(uncached=("uncached", "median"), cached=("cached", "min"),
                                     unit=("unit", "first")).reset_index()
med.to_csv(f"{out}/memmove.csv", index=False)
print(f"{len(pads)} layouts, uncached median and cached best -> {out}/memmove.csv ({len(med)} rows)")
PY

mkdir -p "$OUT/plots"
python3 "$ROOT/test/memmove/shz_memmove_plot.py" "$OUT/memmove.csv" "$OUT/plots"
echo "plots: $OUT/plots"
