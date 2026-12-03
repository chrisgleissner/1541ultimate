#!/usr/bin/env bash
# usage: firmware_fingerprint.sh [commit]
#
# One hash over the source tree used by the C64 Ultimate firmware. Ignore
# documentation, tests, CI files and the separate U2+L FPGA project.
set -euo pipefail

git ls-tree -r --full-tree "${1:-HEAD}" |
    awk -F'\t' '
        $2 !~ /^(\.github|doc|tests|target\/(pc|fpga\/u2plus_ecp5)|software\/test|software\/custom\/(ci|tests))\// &&
        $2 !~ /^software\/.*\/tests\// &&
        $2 !~ /\.md$/ &&
        $2 !~ /^(AUTHORS\.txt|CONTRIBUTING\.md|README\.txt|changes\.txt|release_notes\.txt|run-tests|\.gitignore|\.clang-format|\.dir-locals\.el|\.project)$/
    ' |
    sha256sum | cut -d' ' -f1
