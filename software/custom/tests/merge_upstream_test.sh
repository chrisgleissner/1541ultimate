#!/usr/bin/env bash
# merge_upstream.sh against two scratch repositories.
set -euo pipefail
script=$(cd "$(dirname "$0")/../ci" && pwd)/merge_upstream.sh
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
export GIT_CONFIG_GLOBAL=/dev/null GIT_CONFIG_NOSYSTEM=1

fail() { echo "merge_upstream_test: $1" >&2; exit 1; }
write() { mkdir -p "$(dirname "$1")"; echo "$2" >"$1"; git add "$1"; }
commit() { git -c user.name=t -c user.email=t@example.invalid commit --quiet -m "$1"; }

git init --quiet -b master "$work/upstream"
cd "$work/upstream"
write code.c base
write .github/workflows/build.yml base
commit base
git clone --quiet "$work/upstream" "$work/fork"
cd "$work/fork"
write custom.c ours
write .github/workflows/build.yml ours
write .github/workflows/fork.yml ours
commit custom

# upstream changes code and both an existing and a new workflow
cd "$work/upstream"
write other.c new
write .github/workflows/build.yml theirs
write .github/workflows/new.yml theirs
commit change
upstream=$(git rev-parse HEAD)
cd "$work/fork"
before=$(git rev-parse HEAD)
merged=$(bash "$script" "$work/upstream" "$upstream")
[ "$(git rev-parse "$merged^1")" = "$before" ] || fail "first parent is not the branch"
[ "$(git rev-parse "$merged^2")" = "$upstream" ] || fail "second parent is not upstream"
[ -f other.c ] || fail "upstream change missing"
git diff --quiet "$before" "$merged" -- .github/workflows || fail "workflows changed"
[ -z "$(git status --porcelain)" ] || fail "work tree not clean"
[ "$(bash "$script" "$work/upstream" "$upstream")" = "$merged" ] || fail "contained commit changed the branch"
git reset --quiet --hard "$before"
sleep 1
[ "$(bash "$script" "$work/upstream" "$upstream")" = "$merged" ] || fail "merge is not reproducible"

# a conflict in code is reported and leaves the branch alone
cd "$work/upstream"
write custom.c theirs
commit conflict
cd "$work/fork"
status=0
files=$(bash "$script" "$work/upstream" "$(git -C "$work/upstream" rev-parse HEAD)" 2>&1 >/dev/null) || status=$?
[ "$status" -eq 2 ] || fail "conflict exit status $status"
grep -qx custom.c <<<"$files" || fail "conflicting file not named"
[ "$(git rev-parse HEAD)" = "$merged" ] && [ -z "$(git status --porcelain)" ] || fail "conflict left changes"

# an unknown commit is an error, not a conflict
status=0
bash "$script" "$work/upstream" 0123456789012345678901234567890123456789 >/dev/null 2>&1 || status=$?
[ "$status" -ne 0 ] && [ "$status" -ne 2 ] || fail "unknown commit exit status $status"

echo "merge_upstream_test: OK"
