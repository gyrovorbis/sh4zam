#!/bin/bash
set -eo pipefail

if [ "$1" = "-h" ] || [ "$1" = "--help" ]; then
    echo "usage: $0 [tag] [pad...]   (default: tag=latest, pads=0 2080 4160 6240)"
    echo "env:   BUILD_DIR (build-bench), DC_IP (10.0.0.18), HANG_SECS (60)"
    echo "       STAGE (all|build|run), OUT_DIR (\$BUILD_DIR/memcpy_bench/<tag>)"
    exit 0
fi

TAG=${1:-latest}; shift || true
PADS=("$@"); [ ${#PADS[@]} -eq 0 ] && PADS=(0 2080 4160 6240)

ROOT=$(cd "$(dirname "$0")/.." && pwd)
BASE=$ROOT/${BUILD_DIR:-build-bench}
DC_IP=${DC_IP:-10.0.0.18}
HANG_SECS=${HANG_SECS:-60}
OUT=${OUT_DIR:-$BASE/memcpy_bench/$TAG}
STAGE=${STAGE:-all}

set +u
source /opt/toolchains/dc/environ.sh >/dev/null 2>&1
export KOS_CFLAGS=$(echo "$KOS_CFLAGS" | sed 's/-flto=auto//g; s/-flto//g; s/-ffat-lto-objects//g')

mkdir -p "$OUT"
cd "$ROOT"

build_pad() {
    local P=$1 PH=$2 B=$BASE/pad_$P
    if [ -f "$B/CMakeCache.txt" ]; then
        kos-cmake -S "$ROOT" -B "$B" > "$OUT/configure_$P.log" 2>&1 || return 1
    else
        kos-cmake -S "$ROOT" -B "$B" -DCMAKE_BUILD_TYPE=Release -DSHZ_ENABLE_TESTS=on \
                  -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF > "$OUT/configure_$P.log" 2>&1 || return 1
    fi
    local INC=$B/test/shz_memcpy_plot_pad.inc
    local WANT=$(printf '#define SHZ_MEMCPY_PLOT_PAD %s\n#define BENCHMARK_LINE_PHASE %s' "$P" "$PH")
    [ "$(cat "$INC" 2>/dev/null)" = "$WANT" ] || echo "$WANT" > "$INC"
    make -C "$B" -j"$(nproc)" Sh4zamMemcpyPlot > "$OUT/build_$P.log" 2>&1 || return 1
    cp "$B/test/Sh4zamMemcpyPlot.elf" "$OUT/pad_$P.elf"
}

if [ "$STAGE" != run ]; then
echo "building pads ${PADS[*]} in parallel"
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

run_elf() {
    local elf=$1 log=$2
    if ! ping -c1 -W1 "$DC_IP" >/dev/null 2>&1; then
        command -v dc-power >/dev/null && dc-power on >/dev/null 2>&1
        for _ in $(seq 60); do ping -c1 -W1 "$DC_IP" >/dev/null 2>&1 && break; sleep 1; done
    fi
    $KOS_LOADER "$elf" > "$log" 2>&1 &
    local pid=$! last=0 idle=0 sz
    while kill -0 $pid 2>/dev/null; do
        sleep 1
        sz=$(stat -c %s "$log")
        if [ "$sz" = "$last" ]; then idle=$((idle+1)); else idle=0; last=$sz; fi
        if [ "$(grep -c CMD_DONEBIN "$log")" -gt 2 ]; then echo "UPLOAD WEDGED"; break; fi
        if [ $idle -ge "$HANG_SECS" ]; then echo "HANG: no output for ${HANG_SECS}s"; break; fi
    done
    if kill -0 $pid 2>/dev/null; then
        pkill -x dc-tool-ip || true
        kill $pid 2>/dev/null || true
        command -v dc-reboot >/dev/null && dc-reboot >/dev/null 2>&1
        tail -15 "$log"
        return 1
    fi
    wait $pid
}

for P in "${PADS[@]}"; do
    echo "running pad=$P"
    rm -f shz_memcpy.csv
    run_elf "$OUT/pad_$P.elf" "$OUT/run_$P.log" || { echo "RUN FAILED pad=$P"; exit 1; }
    grep -aq "memcpy_plot: PASSED" "$OUT/run_$P.log" || { echo "RUN FAILED pad=$P (see $OUT/run_$P.log)"; exit 1; }
    mv shz_memcpy.csv "$OUT/pad_$P.csv"
done

python3 -I - "$OUT" "${PADS[@]}" <<'PY'
import sys, pandas as pd
out, pads = sys.argv[1], sys.argv[2:]
k = ["workload", "function", "size_args", "src_align", "dst_align", "bytes"]
cat = pd.concat([pd.read_csv(f"{out}/pad_{p}.csv") for p in pads])
med = cat.groupby(k, sort=False).agg(uncached=("uncached", "median"), cached=("cached", "median"),
                                     unit=("unit", "first")).reset_index()
med.to_csv(f"{out}/memcpy.csv", index=False)
print(f"median of {len(pads)} layouts -> {out}/memcpy.csv ({len(med)} rows)")
PY

mkdir -p "$OUT/plots"
python3 -I "$ROOT/test/shz_memcpy_plot.py" "$OUT/memcpy.csv" "$OUT/plots"
echo "plots: $OUT/plots"
