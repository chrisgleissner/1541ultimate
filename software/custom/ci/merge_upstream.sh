#!/usr/bin/env bash
# usage: merge_upstream.sh <upstream-url> <upstream-commit>
#
# Merges an upstream commit into the checked out branch and prints the resulting
# commit. The same two parents always give the same commit, so a later job can
# repeat the merge and push exactly what was built.
#
# The branch keeps its own .github/workflows: GitHub rejects a push by a workflow
# token that changes them, and upstream's workflows do not run in this fork.
#
# Exit status: 0 merged or already contained, 2 merge conflict (files on stderr),
# anything else an error.
set -euo pipefail

url=$1
upstream=$2
git fetch --quiet --tags "$url" "$upstream"

if git merge-base --is-ancestor "$upstream" HEAD; then
    git rev-parse HEAD
    exit 0
fi

export GIT_AUTHOR_NAME="ue2-firmware"
export GIT_AUTHOR_EMAIL="41898282+github-actions[bot]@users.noreply.github.com"
export GIT_COMMITTER_NAME="$GIT_AUTHOR_NAME"
export GIT_COMMITTER_EMAIL="$GIT_AUTHOR_EMAIL"
GIT_AUTHOR_DATE=$(git show -s --format=%cI "$upstream")
export GIT_AUTHOR_DATE GIT_COMMITTER_DATE="$GIT_AUTHOR_DATE"

git merge --quiet --no-ff --no-commit "$upstream" >&2 || true
# Without a merge in progress it failed for a reason other than a conflict.
git rev-parse --quiet --verify MERGE_HEAD >/dev/null

git rm -r --quiet --cached --ignore-unmatch .github/workflows >&2
rm -rf .github/workflows
git checkout --quiet HEAD -- .github/workflows

conflicts=$(git diff --name-only --diff-filter=U)
if [ -n "$conflicts" ]; then
    echo "$conflicts" >&2
    git merge --abort
    exit 2
fi
git commit --quiet --no-verify -m "Merge upstream master ${upstream:0:10}"
git rev-parse HEAD
