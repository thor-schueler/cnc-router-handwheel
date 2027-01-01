#!/usr/bin/env bash
# Turns the commits between a base and HEAD into one patch file per commit, numbered in the order to apply,
# and checks that they apply one after the other with `git apply` on a scratch copy of the base.
#
# Usage: make_patches.sh <base-ref> <output-dir> [repo-dir]
#   base-ref    the commit or branch the patches are meant for (for example origin/master)
#   output-dir  where the .patch files go (created; existing .patch files in it are removed)
#   repo-dir    the repository (default: current directory)
#
# Prints the files, then "all N patches apply in order on <base>" or the first one that does not.
set -euo pipefail

base="${1:?usage: make_patches.sh <base-ref> <output-dir> [repo-dir]}"
out="${2:?usage: make_patches.sh <base-ref> <output-dir> [repo-dir]}"
repo="${3:-.}"

cd "$repo"
git rev-parse --git-dir >/dev/null
base_sha=$(git rev-parse --verify "$base^{commit}")
count=$(git rev-list --count "$base_sha..HEAD")
if [ "$count" -eq 0 ]; then echo "no commits between $base and HEAD" >&2; exit 1; fi
if [ -n "$(git rev-list --merges "$base_sha..HEAD")" ]; then echo "merge commits between $base and HEAD: rebase first" >&2; exit 1; fi
if ! git merge-base --is-ancestor "$base_sha" HEAD; then echo "$base is not an ancestor of HEAD: rebase first" >&2; exit 1; fi

mkdir -p "$out"
rm -f "$out"/*.patch
git format-patch -o "$out" "$base_sha..HEAD" >/dev/null
ls -1 "$out"/*.patch

# Check: apply every patch in order on a scratch worktree of the base.
scratch=$(mktemp -d)
cleanup() { git worktree remove --force "$scratch" >/dev/null 2>&1 || true; rm -rf "$scratch"; }
trap cleanup EXIT
git worktree add -q --detach "$scratch" "$base_sha" >/dev/null 2>&1
n=0
for p in "$out"/*.patch; do
  n=$((n + 1))
  patch=$(cd "$(dirname "$p")" && pwd)/$(basename "$p")
  if ! git -C "$scratch" apply --index "$patch" 2>/tmp/make_patches_err; then
    echo "patch $n does not apply on the result of the earlier ones: $(basename "$p")" >&2
    cat /tmp/make_patches_err >&2
    exit 1
  fi
  git -C "$scratch" -c user.name=check -c user.email=check@example.invalid commit -q -m "check $n"
done
echo "all $n patches apply in order on $(git rev-parse --short "$base_sha")"
