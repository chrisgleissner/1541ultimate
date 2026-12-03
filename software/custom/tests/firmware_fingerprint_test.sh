#!/usr/bin/env bash
# firmware_fingerprint.sh against a scratch repository.
set -euo pipefail
script=$(cd "$(dirname "$0")/../ci" && pwd)/firmware_fingerprint.sh
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
export GIT_CONFIG_GLOBAL=/dev/null GIT_CONFIG_NOSYSTEM=1

fail() { echo "firmware_fingerprint_test: $1" >&2; exit 1; }
change() {
    mkdir -p "$(dirname "$1")"
    echo "$2" >"$1"
    git add "$1"
    git -c user.name=t -c user.email=t@example.invalid commit --quiet -m change
    bash "$script"
}

git init --quiet "$work/repo"
cd "$work/repo"
base=$(change software/u64/a.cc base)
for path in README.md software/custom/README.md doc/a.txt tests/a.py .github/workflows/a.yml \
            software/custom/tests/a.cc software/custom/ci/a.sh software/api/tests/a.cc \
            target/pc/linux/a.cc target/fpga/u2plus_ecp5/u2p_ecp5.fdc software/test/a.cc run-tests; do
    [ "$(change "$path" new)" = "$base" ] || fail "$path changed the fingerprint"
done
previous=$base
for path in software/u64/a.cc software/custom/lights.h software/6502/a.asm target/u64ii/Makefile \
            external/u64e2_50t.bit html/index.html roms/a.bin Makefile; do
    next=$(change "$path" changed)
    [ "$next" != "$previous" ] || fail "$path did not change the fingerprint"
    previous=$next
done
git update-index --chmod=+x software/u64/a.cc
git -c user.name=t -c user.email=t@example.invalid commit --quiet -m mode
[ "$(bash "$script")" != "$previous" ] || fail "a mode change did not change the fingerprint"
[ "$(bash "$script" HEAD~1)" = "$previous" ] || fail "the commit argument is ignored"

echo "firmware_fingerprint_test: OK"
