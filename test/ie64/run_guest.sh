#!/bin/sh

if [ "$#" -lt 3 ]; then
    printf 'Usage: %s <engine> <image> <expected-status> [engine flags...]\n' "$0" >&2
    exit 2
fi

engine=$1
image=$2
expected_status=$3
shift 3
mode=${*:-JIT}

runtime_dir=$(mktemp -d) || exit 1
trap 'rm -rf "$runtime_dir"' 0
trap 'exit 1' HUP INT TERM

status=0
XDG_RUNTIME_DIR="$runtime_dir" HOME="$runtime_dir" \
    timeout -k 5 300 "$engine" -ie64 "$@" "$image" || status=$?

if [ "$status" = 0 ] || [ "$status" != "$expected_status" ]; then
    printf '%s (%s) exited with status %s, expected nonzero status %s\n' \
        "$image" "$mode" "$status" "$expected_status" >&2
    exit 1
fi

printf '%s (%s) exited with status %s\n' "$image" "$mode" "$status"
