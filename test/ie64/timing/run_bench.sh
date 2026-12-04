#!/bin/sh
set -eu
set -f
export LC_ALL=C

runs=${1-5}
case "$runs" in
    ''|*[!0-9]*) runs=0 ;;
esac
if [ "$#" -gt 1 ] || ! [ "$runs" -gt 0 ]; then
    printf 'Usage: IE64_SDK=<sdk> IE64_ENGINE=<engine> %s [runs]\n' "$0" >&2
    exit 2
fi
: "${IE64_SDK:?Set IE64_SDK to the IE64 SDK directory}"
: "${IE64_ENGINE:?Set IE64_ENGINE to the headless engine}"
case "$IE64_SDK" in
    /*) ;;
    *) IE64_SDK="$PWD/$IE64_SDK" ;;
esac

script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
worktree=$(CDPATH= cd -- "$script_dir/../../.." && pwd)
build=$(mktemp -d "${TMPDIR:-/tmp}/shz-bench.XXXXXXXX")
trap 'rm -rf -- "$build"' 0
trap 'exit 1' HUP INT TERM

opt=${OPT:--O2}
bench_cppflags=${BENCH_CPPFLAGS-}
archive=$build/lib/libsh4zam.a
make -C "$worktree" -f Makefile.ie64 all BUILD="$build/lib" OPT="$opt" \
    LIB_CPPFLAGS="$bench_cppflags" EXTRA_CFLAGS="${EXTRA_CFLAGS:-}"

build_image() {
    kind=$1
    shift
    printf 'BUILD %s -std=c23 %s' "$kind" "$opt"
    for flag in "$@" $bench_cppflags; do
        printf ' %s' "$flag"
    done
    printf '\n'
    "$IE64_SDK/bin/ie64-cproc" -std=c23 "$opt" -I"$worktree/include" "$@" \
        $bench_cppflags --map "$build/$kind.map" -o "$build/$kind.ie64" \
        "$script_dir/bench.c" "$archive"
    printf 'IMAGE %s bytes=%s\n' "$kind" "$(wc -c < "$build/$kind.ie64")"
}

run_image() (
    mode=$1
    kind=$2
    set --
    if [ "$mode" = interpreter ]; then
        set -- -nojit
    fi

    address=$(awk '$2 == "bench_report" && $1 ~ /^0x[0-9a-fA-F]+$/ { print $1; found++ }
        END { if (found != 1) exit 1 }' "$build/$kind.map") || {
        printf 'Cannot locate bench_report in %s.map\n' "$kind" >&2
        exit 1
    }
    printf 'BENCH_REPORT = %s\nBENCH_MODE = "%s"\n' "$address" "$mode" > "$build/run.ies"
    cat "$script_dir/read_bench.ies" >> "$build/run.ies"

    runtime_dir=$(mktemp -d)
    trap 'rm -rf -- "$runtime_dir"' 0
    trap 'exit 1' HUP INT TERM
    status=0
    XDG_RUNTIME_DIR="$runtime_dir" HOME="$runtime_dir" \
        timeout -k 5 300 "$IE64_ENGINE" -ie64 "$@" -script "$build/run.ies" "$build/$kind.ie64" \
        > "$build/engine.log" 2>&1 || status=$?
    if [ "$status" -ne 73 ]; then
        cat "$build/engine.log" >&2
        printf '%s %s exited %s, expected 73\n' "$mode" "$kind" "$status" >&2
        exit 1
    fi
    if ! awk '/^BENCH_RESULT / && NF == 8 { $1 = ""; print substr($0, 2); found++ }
        END { if (found != 1) exit 1 }' "$build/engine.log"; then
        cat "$build/engine.log" >&2
        printf 'Expected one benchmark result from %s %s\n' "$mode" "$kind" >&2
        exit 1
    fi
)

# EXTRA_CFLAGS and BENCH_CPPFLAGS contain whitespace-separated compiler arguments.
build_image bench ${EXTRA_CFLAGS:-}
build_image control ${EXTRA_CFLAGS:-} -DBENCH_CONTROL

reference=
for mode in jit interpreter; do
    pairs="$build/$mode.tsv"
    run=1
    while [ "$run" -le "$runs" ]; do
        bench=$(run_image "$mode" bench)
        control=$(run_image "$mode" control)
        read -r elapsed warm checksum iterations clock native helpers <<EOF
$bench
EOF
        read -r control_elapsed control_warm control_checksum control_iterations control_clock control_native control_helpers <<EOF
$control
EOF
        if [ "$warm" != "$checksum" ] || [ "$warm" != "$control_warm" ] ||
           [ "$warm" != "$control_checksum" ] || [ "$iterations" != "$control_iterations" ] ||
           [ "$clock" != "$control_clock" ] ||
           [ "${reference:-$checksum $iterations $clock}" != "$checksum $iterations $clock" ]; then
            printf '%s run %s: inconsistent checksum, iteration count or clock\nbench: %s\ncontrol: %s\n' \
                "$mode" "$run" "$bench" "$control" >&2
            exit 1
        fi
        reference="$checksum $iterations $clock"
        native_delta=-
        helpers_delta=-
        if [ "$mode" = jit ]; then
            native_delta=$((native - control_native))
            helpers_delta=$((helpers - control_helpers))
        fi

        printf 'RUN mode=%s run=%s status=73/73 clock=%s bench=%s control=%s checksum=%s native_retired=%s/%s native_delta=%s helper_exits=%s/%s helper_delta=%s\n' \
            "$mode" "$run" "$clock" "$elapsed" "$control_elapsed" "$checksum" \
            "$native" "$control_native" "$native_delta" "$helpers" "$control_helpers" "$helpers_delta"
        printf '%s\t%s\t%s\t%s\n' "$elapsed" "$control_elapsed" "$native_delta" "$helpers_delta" >> "$pairs"
        run=$((run + 1))
    done

    python3 - "$pairs" "$mode" "$iterations" "$clock" "$checksum" <<'PY'
import json
import os
import sys
from statistics import median

path, mode, iterations, clock, checksum = sys.argv[1:]
with open(path, encoding="ascii") as source:
    bench, control, native, helpers = zip(*(line.split() for line in source))

def elapsed_stats(column):
    values = list(map(int, column))
    return {"median": median(values), "min": min(values), "max": max(values)}

summary = {
    "mode": mode,
    "runs": len(bench),
    "iterations": int(iterations),
    "clock": clock,
    "checksum": checksum,
    "bench": elapsed_stats(bench),
    "control": elapsed_stats(control),
}
if mode == "jit":
    summary["native_retired_delta_median"] = median(map(int, native))
    summary["helper_exits_delta_median"] = median(map(int, helpers))
print("BENCH_SUMMARY " + json.dumps(summary, separators=(",", ":")))

gates = (
    ("BENCH_MAX_NATIVE_DELTA", native, "natively retired instruction difference"),
    ("BENCH_MAX_HELPER_EXITS", helpers, "helper exit difference"),
)
for variable, column, name in (gates if mode == "jit" else ()):
    limit = os.environ.get(variable)
    if not limit:
        continue
    worst = max(map(int, column))
    if worst > int(limit):
        sys.exit(f"The {name} {worst} is above {variable}={limit}")
    if worst < int(limit):
        print(f"The {name} {worst} is below {variable}={limit}; lower the baseline", file=sys.stderr)
PY
done
