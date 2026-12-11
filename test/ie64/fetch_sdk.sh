#!/bin/sh
# Downloads the Intuition Engine Host SDK release that the IE64 build is
# tested with, checks its SHA-256, unpacks it under DIR and prints the SDK
# directory. An archive already there is checked and reused, and the SDK is
# unpacked again on every run, so do not fetch while a build uses it. Run one
# fetch at a time for each DIR.
#
#   IE64_SDK=$(sh test/ie64/fetch_sdk.sh DIR) && export IE64_SDK
#
# IE64_SDK_BASE_URL replaces the download location, such as with a mirror.
set -eu

version=1.0.17
base=${IE64_SDK_BASE_URL:-https://intuitionengine.io/assets/sdk/$version}

if [ "$#" -ne 1 ]; then
    printf 'Usage: %s DIR\n' "$0" >&2
    exit 2
fi

case "$(uname -s) $(uname -m)" in
    "Linux x86_64")
        platform=linux-amd64
        sha256=526cc5237f4b988a750bc9824c7edaa3a315e241f042a2ecf6d4760924314eb8 ;;
    "Linux aarch64" | "Linux arm64")
        platform=linux-arm64
        sha256=f7e89dd91e602e7c79862120a1e89a143ec910d259583a2bc08ddef089e25dff ;;
    *)
        printf 'There is no Host SDK %s package for %s %s\n' "$version" "$(uname -s)" "$(uname -m)" >&2
        exit 1 ;;
esac

name=intuition-engine-host-sdk-$platform
mkdir -p "$1/$version"
dir=$(CDPATH= cd -- "$1/$version" && pwd)
archive=$dir/$name.tar.xz

verified() {
    [ -f "$1" ] && printf '%s  %s\n' "$sha256" "$1" | sha256sum -c --status -
}

tmp=$(mktemp -d "$dir/.fetch.XXXXXX")
trap 'rm -rf -- "$tmp"' 0
trap 'exit 1' HUP INT TERM

if ! verified "$archive"; then
    curl -fsSL -o "$tmp/$name.tar.xz" "$base/$name.tar.xz"
    if ! verified "$tmp/$name.tar.xz"; then
        printf '%s/%s.tar.xz does not have the expected SHA-256\n' "$base" "$name" >&2
        exit 1
    fi
    mv -f "$tmp/$name.tar.xz" "$archive"
fi

tar -xJf "$archive" -C "$tmp"
rm -rf -- "$dir/$name"
mv "$tmp/$name" "$dir/$name"
printf '%s\n' "$dir/$name"
