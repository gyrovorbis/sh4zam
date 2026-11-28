#!/bin/sh
# Builds every fixture for IE64 at -O0 and -O2, and for the host if
# FX_HOST_CC (default gcc) is installed, runs each with the JIT, the
# interpreter and the host build, and prints a table of the exit statuses.
# jit-smoke runs first, so the run fails on a host where the engine cannot
# use the JIT.
# Set IE64_SDK and IE64_ENGINE; BUILD selects the output directory (default
# build-ie64-fixtures).
set -eu

: "${IE64_SDK:?Set IE64_SDK to the IE64 SDK directory}"
: "${IE64_ENGINE:?Set IE64_ENGINE to the headless engine}"
case "$IE64_SDK" in /*) ;; *) IE64_SDK="$PWD/$IE64_SDK" ;; esac
case "$IE64_ENGINE" in /*) ;; *) IE64_ENGINE="$PWD/$IE64_ENGINE" ;; esac
build=${BUILD:-}
case "$build" in ""|/*) ;; *) build="$PWD/$build" ;; esac
export IE64_SDK IE64_ENGINE

script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$script_dir/../../.."
build=${build:-build-ie64-fixtures}
mkdir -p "$build"

guest_status() (
    image=$1
    expected=$2
    mode=$3
    shift 3

    status=0
    log="$image.$mode.log"
    sh test/ie64/run_guest.sh "$IE64_ENGINE" "$image" "$expected" "$@" > "$log" 2>&1 || status=$?
    actual=$(sed -n '$s/.* exited with status \([0-9][0-9]*\).*/\1/p' "$log")
    if [ "$status" -ne 0 ] || [ "$actual" != "$expected" ]; then
        cat "$log" >&2
        printf '%s!\n' "${actual:-error}"
    else
        printf '%s\n' "$actual"
    fi
)

host_status() (
    host=$1
    expected=$2
    status=0
    "$host" > "$host.log" 2>&1 || status=$?
    if [ "$status" -ne "$expected" ]; then
        printf '%s exited %s, expected %s\n' "$host" "$status" "$expected" >&2
        cat "$host.log" >&2
        printf '%s!\n' "$status"
    else
        printf '%s\n' "$status"
    fi
)

fixtures=$(make --no-print-directory -f Makefile.ie64 fixtures-names)
result=0
host_cc=${FX_HOST_CC:-gcc}
if ! command -v "$host_cc" > /dev/null 2>&1; then
    printf '%s not found, so the host column is skipped\n' "$host_cc" >&2
    host_cc=
fi
printf '%-4s %-17s %8s %8s %8s %8s %8s\n' OPT IMAGE BYTES EXPECT JIT INTERP HOST
for opt in -O0 -O2; do
    out="$build/fixtures-${opt#-}"
    log="$build/build${opt}.log"
    if ! make --no-print-directory -f Makefile.ie64 "BUILD=$out" "OPT=$opt" \
        -k fixtures-images jit-smoke > "$log" 2>&1; then
        printf '%s build or jit-smoke failed, see %s\n' "$opt" "$log" >&2
        cat "$log" >&2
        result=1
        continue
    fi
    host_built=
    if [ -n "$host_cc" ]; then
        if make --no-print-directory -f Makefile.ie64 "BUILD=$out" "OPT=$opt" \
            "FX_HOST_CC=$host_cc" -k fixtures-host >> "$log" 2>&1; then
            host_built=1
        else
            printf '%s host build failed, see %s\n' "$opt" "$log" >&2
            result=1
        fi
    fi

    for fixture in $fixtures; do
        for suffix in "" -fail; do
            variant="$fixture$suffix"
            image="$out/fx/$variant.ie64"
            expected=73
            if [ -n "$suffix" ]; then
                expected=74
            fi
            size=$(wc -c < "$image")
            jit=$(guest_status "$image" "$expected" jit)
            interp=$(guest_status "$image" "$expected" interp -nojit)
            host=-
            if [ -n "$host_built" ]; then
                host=$(host_status "$out/fx/$variant.host" "$expected")
            fi
            printf '%-4s %-17s %8s %8s %8s %8s %8s\n' "$opt" "$variant" "$size" "$expected" "$jit" "$interp" "$host"
            if [ "$jit" != "$expected" ] || [ "$interp" != "$expected" ] ||
               { [ -n "$host_built" ] && [ "$host" != "$expected" ]; }; then
                result=1
            fi
        done
    done
done

exit "$result"
