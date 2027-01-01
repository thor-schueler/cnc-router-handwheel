#!/usr/bin/env bash
# Shows which remote branches can be deleted after squash merges.
#
# After a squash merge a branch looks ahead and behind master although its content is in master. For every remote
# branch this script finds its pull request (the head of refs/pull/N/head equals the branch tip), finds the squash
# commit on the base branch (the first-parent commit whose subject ends in "(#N)"), and compares every file the
# branch touched between the branch tip and that squash commit. No difference means everything is in master.
#
# Usage: check_merged_branches.sh [remote] [base-branch] [repo-dir]    (defaults: origin master .)
# Needs a full clone (not shallow). Reads only; deletes nothing. Prints the delete commands at the end.
set -euo pipefail

remote="${1:-origin}"
base="${2:-master}"
repo="${3:-.}"
cd "$repo"

if [ "$(git rev-parse --is-shallow-repository)" = "true" ]; then echo "shallow clone: fetch the full history first" >&2; exit 1; fi
git fetch -q --prune "$remote"
base_ref="$remote/$base"
git rev-parse --verify "$base_ref^{commit}" >/dev/null

pr_heads=$(git ls-remote "$remote" 'refs/pull/*/head' || true)
safe=()
printf '%-34s %-6s %-9s %s\n' BRANCH PR SQUASH RESULT
while read -r b; do
  [ -z "$b" ] && continue
  [ "$b" = "$base" ] && continue
  tip=$(git rev-parse "$remote/$b")
  mb=$(git merge-base "$base_ref" "$tip")
  if [ "$mb" = "$tip" ]; then
    printf '%-34s %-6s %-9s %s\n' "$b" - - "contained in $base (nothing unique): safe"
    safe+=("$b"); continue
  fi
  pr=$(printf '%s\n' "$pr_heads" | awk -v t="$tip" '$1 == t { sub("refs/pull/", "", $2); sub("/head", "", $2); print $2; exit }')
  if [ -z "$pr" ]; then
    printf '%-34s %-6s %-9s %s\n' "$b" - - "KEEP: no pull request has this tip (unmerged or pushed after the PR)"
    continue
  fi
  squash=$(git log --first-parent --format='%h %s' "$base_ref" | awk -v pat="(#$pr)" 'index($0, pat) { print $1; exit }')
  if [ -z "$squash" ]; then
    printf '%-34s %-6s %-9s %s\n' "$b" "#$pr" - "KEEP: no commit on $base ends in (#$pr): PR not merged, or merged another way"
    continue
  fi
  files=$(git diff --name-only "$mb" "$tip")
  if [ -z "$files" ]; then differ=0; else differ=$(git diff --name-only "$squash" "$tip" -- $files | wc -l); fi
  if [ "$differ" -eq 0 ]; then
    printf '%-34s %-6s %-9s %s\n' "$b" "#$pr" "$squash" "safe: all $(printf '%s\n' "$files" | grep -c .) touched files identical to the squash commit"
    safe+=("$b")
  else
    printf '%-34s %-6s %-9s %s\n' "$b" "#$pr" "$squash" "KEEP: $differ file(s) differ from the squash commit"
  fi
done < <(git for-each-ref --format='%(refname:strip=3)' "refs/remotes/$remote" | grep -v '^HEAD$')

echo
if [ ${#safe[@]} -gt 0 ]; then
  echo "To delete the safe branches (run it yourself):"
  echo "  git push $remote --delete ${safe[*]}"
  echo "  git fetch --prune"
  echo "  git branch -D ${safe[*]}      # local copies; -D because squash merges make -d refuse"
fi
