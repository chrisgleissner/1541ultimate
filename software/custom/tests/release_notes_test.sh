#!/usr/bin/env bash
# release_notes.sh against a scratch repository with an upstream and an Ecru branch.
set -euo pipefail
script=$(cd "$(dirname "$0")/../ci" && pwd)/release_notes.sh
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
export GIT_CONFIG_GLOBAL=/dev/null GIT_CONFIG_NOSYSTEM=1 GITHUB_REPOSITORY=owner/ecru

fail() { echo "release_notes_test: $1" >&2; echo "$notes" >&2; exit 1; }
has() { grep -qF -- "$1" <<<"$notes" || fail "missing: $1"; }
lacks() { ! grep -qF -- "$1" <<<"$notes" || fail "unexpected: $1"; }
commit() { git -c user.name=t -c user.email=t@example.invalid commit --quiet --allow-empty "$@"; }
change() { mkdir -p "$(dirname "$1")"; echo "$2" >>"$1"; git add "$1"; commit -m "$3"; }

git init --quiet -b master "$work/repo"
cd "$work/repo"
mkdir .github
printf '# Ecru\n<!-- ecru:features -->\n- **Lights.** They glow.\n<!-- /ecru:features -->\n## Install\n' >.github/README.md
git add .github/README.md
change software/a.cc base "Base"
git branch ecru
change software/b.cc old "Old upstream change"
up_prev=$(git rev-parse HEAD)

git checkout --quiet ecru
git -c user.name=t -c user.email=t@example.invalid merge --quiet --no-edit "$up_prev"
built_prev=$(git rev-parse HEAD)
printf -- '- Built commit: %s\n- 1541ultimate source: GideonZ/1541ultimate@%s\n' "$built_prev" "$up_prev" >"$work/prev.md"

git checkout --quiet master
git checkout --quiet -b feature
change software/c.cc pr "Work in a pull request"
git checkout --quiet master
git -c user.name=t -c user.email=t@example.invalid merge --quiet --no-ff feature \
    -m "Merge pull request #12 from someone/feature" -m "Fix the drive (#7), thanks @bob"
change software/d.cc direct "Direct upstream commit"
up=$(git rev-parse HEAD)

git checkout --quiet ecru
change software/custom/lights.h on "Make the lights brighter"
change .github/README.md more "Reword the README"
change software/custom/tests/t.sh t "Test the lights"
git -c user.name=t -c user.email=t@example.invalid merge --quiet --no-edit "$up"
built=$(git rev-parse HEAD)

mkdir "$work/dist"
echo cfw >"$work/dist/ecru-1.cfw"
notes=$(bash "$script" ecru-1 "$built" "$up" fp "$work/dist" "$work/prev.md")
has "**From 1541ultimate**"
has "- Direct upstream commit"
has "- Fix the drive (GideonZ/1541ultimate#7), thanks \`@bob\` ([PR 12](https://github.com/GideonZ/1541ultimate/pull/12))"
lacks "Work in a pull request"
lacks "Old upstream change"
has "**In Ecru's own additions**"
has "- Make the lights brighter"
lacks "Reword the README"
lacks "Test the lights"
has "- **Lights.** They glow."
lacks "ecru:features"
has "Built commit: $built"
has "GideonZ/1541ultimate@$up"
has "/compare/$built_prev...$built"
has "SHA-256 of \`ecru-1.cfw\`: \`$(sha256sum "$work/dist/ecru-1.cfw" | cut -d' ' -f1)\`"
has "Firmware fingerprint: \`fp\`"

# The notes repeat the lines they read, so they can serve as the next previous notes.
notes=$(bash "$script" ecru-2 "$built" "$up" fp "$work/dist" <(echo "$notes"))
has "Nothing visible changed since the previous build."

notes=$(bash "$script" ecru-3 "$built" "$up" fp "$work/dist")
has "This is the first Ecru build."
notes=$(printf -- '- Built commit: %040d\n' 0 | bash "$script" ecru-4 "$built" "$up" fp "$work/dist" /dev/stdin)
has "This is the first Ecru build."

echo "release_notes_test: OK"
