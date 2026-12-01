#!/usr/bin/env bash
# usage: firmware_fingerprint.sh [commit]
#
# One hash over everything in a commit that can go into the firmware. Commits that
# differ only in documentation, tests or CI files give the same hash, and so get
# no release of their own.
set -euo pipefail

git ls-tree -r --full-tree "${1:-HEAD}" |
    awk -F'\t' '
        $2 !~ /^(\.github|doc|tests|target\/pc|software\/test|software\/custom\/(ci|tests))\// &&
        $2 !~ /^software\/.*\/tests\// &&
        $2 !~ /\.md$/ &&
        $2 !~ /^(AUTHORS\.txt|CONTRIBUTING\.md|README\.txt|changes\.txt|release_notes\.txt|run-tests|\.gitignore|\.clang-format|\.dir-locals\.el|\.project)$/
    ' |
    sha256sum | cut -d' ' -f1
