#!/bin/sh
set -eu

if [ "$#" -ne 2 ]; then
    printf 'Usage: %s <engine> <image>\n' "$0" >&2
    exit 2
fi

script_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
runtime_dir=$(mktemp -d)
trap 'rm -rf -- "$runtime_dir"' 0
trap 'exit 1' HUP INT TERM

XDG_RUNTIME_DIR="$runtime_dir" HOME="$runtime_dir" \
    timeout -k 5 300 "$1" -ie64 -script "$script_dir/jit_smoke.ies" "$2"
