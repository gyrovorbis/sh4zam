#!/bin/bash
# Prepares a release:
#   ./util/release.sh v1.2.3
# Same as `make release VERSION=v1.2.3`. Updates the version everywhere, reruns every
# benchmark on a Dreamcast, regenerates, builds and checks the website, then commits and
# tags the result. It doesn't push. If a step fails, fix it and run it again.
set -eo pipefail

die() { echo "release: $1" >&2; exit 1; }

case $1 in
    -h|--help) sed -n '2,6s/^# \{0,1\}//p' "$0"; exit 0 ;;
esac

ROOT=$(cd "$(dirname "$0")/.." && pwd)
GIMBAL_VERSION=test/libgimbal/util/gimbal_version.py
CHANGELOG=doc/site/src/content/docs/changelog.md
FILES=(include/sh4zam/shz_version.h CMakeLists.txt doc/Doxyfile doc/site/src/data doc/site/public/benchmarks "$CHANGELOG")
cd "$ROOT"

NUMBER=${1#v}
[[ $NUMBER =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || die "pass the version as VERSION=v1.2.3"
VERSION=v$NUMBER

component() { sed -nE "s/^#define SHZ_VERSION_$1 +([0-9]+).*/\1/p" include/sh4zam/shz_version.h; }
CURRENT=$(component MAJOR).$(component MINOR).$(component PATCH)
[ "$(printf '%s\n' "$CURRENT" "$NUMBER" | sort -V | tail -1)" = "$NUMBER" ] || die "$VERSION is older than the current version, v$CURRENT"
! git rev-parse -q --verify "refs/tags/$VERSION" >/dev/null || die "the tag $VERSION already exists"
[ -f "$GIMBAL_VERSION" ] || die "missing $GIMBAL_VERSION, run: git submodule update --init --recursive"
OTHER=$(git status --porcelain --ignore-submodules=dirty -- . "${FILES[@]/#/:!}")
[ -z "$OTHER" ] || die "commit or stash these first, so they don't end up in the wrong place:"$'\n'"$OTHER"
./doc/site/update-benchmarks.sh --check

has_changelog() { grep -qE "^## $VERSION( |$)" "$CHANGELOG"; }
has_changelog || echo "release: $CHANGELOG has no $VERSION section yet"

echo "== v$CURRENT -> $VERSION"
python3 "$GIMBAL_VERSION" -c util/version.cfg "$NUMBER"

./doc/site/update-benchmarks.sh "$VERSION"

echo "== committing and tagging $VERSION"
git add -- "${FILES[@]}"
git diff --cached --quiet || git commit -q -m "$VERSION version bump." -m "Updated the version, the site's benchmarks and their charts."
git tag -a "$VERSION" -m "Release version $NUMBER"
git show --stat --format='%h %s' HEAD

echo
has_changelog || echo "$CHANGELOG still has no $VERSION section."
echo "Review the site with: make site"
echo "Then push the release: git push origin HEAD $VERSION"
