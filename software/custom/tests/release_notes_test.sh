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
prev_tag=vanilla-20261201
git tag "$prev_tag"
# The manually edited release used bold labels, inline code, and CRLFs.
# shellcheck disable=SC2016
printf -- '- **Built commit:** `%s`\r\n- **1541ultimate source:** `GideonZ/1541ultimate@%s`\r\n' \
    "$built_prev" "$up_prev" >"$work/prev.md"

git checkout --quiet master
git checkout --quiet -b feature
change software/c.cc pr "Work in a pull request"
git checkout --quiet master
git -c user.name=t -c user.email=t@example.invalid merge --quiet --no-ff feature \
    -m "Merge pull request #12 from someone/feature" -m "Fix the drive (#7), thanks @bob"
change software/d.cc direct "Keep the recorder display working (#13)"
change README.txt docs "Clarify upstream documentation"
change software/api/host/tests/probe.cc test "Extend upstream host tests"
change target/fpga/u2plus_ecp5/u2p_ecp5.fdc clocks "Fix U2+L FPGA timing constraints"
up=$(git rev-parse HEAD)

git checkout --quiet ecru
change software/custom/lights.h on "Make the lights brighter"
change software/custom/lights.h off "Make the lights brighter"
change .github/README.md more "Reword the README"
change software/custom/tests/t.sh t "Test the lights"
change release_notes.txt text "Revise historical notes"
git -c user.name=t -c user.email=t@example.invalid merge --quiet --no-edit "$up"
built=$(git rev-parse HEAD)

notes=$(bash "$script" "$built" "$up" fp "$prev_tag" "$work/prev.md")
has "**1541ultimate**"
has "- Keep the recorder display working ([PR 13](https://github.com/GideonZ/1541ultimate/pull/13))"
has "- Fix the drive (GideonZ/1541ultimate#7), thanks \`@bob\` ([PR 12](https://github.com/GideonZ/1541ultimate/pull/12))"
lacks "Work in a pull request"
lacks "Old upstream change"
lacks "Clarify upstream documentation"
lacks "Extend upstream host tests"
lacks "Fix U2+L FPGA timing constraints"
has "**Ecru**"
has "- Make the lights brighter"
[ "$(grep -cF -- '- Make the lights brighter' <<<"$notes")" -eq 1 ] || fail "duplicate title"
lacks "Reword the README"
lacks "Test the lights"
lacks "Revise historical notes"
lacks "They glow."
lacks "## Install"
lacks "Initial Ecru firmware release."
has "Built commit: $built"
has "GideonZ/1541ultimate@$up"
has "/compare/$built_prev...$built"
has "Firmware fingerprint: \`fp\`"
has "build-info asset"

# The new notes can serve as input to the next release, even without a local tag.
notes=$(bash "$script" "$built" "$up" fp '' <(printf '%s\n' "$notes"))
has "No firmware changes to list since the previous release."
lacks "Make the lights brighter"
lacks "Keep the recorder display working"

# If the body has lost its metadata, the tag still gives the Ecru delta.
notes=$(bash "$script" "$built" "$up" fp "$prev_tag" /dev/null)
has "The previous upstream revision is unavailable"
has "Make the lights brighter"
lacks "Initial Ecru firmware release."

notes=$(bash "$script" "$built" "$up" fp)
has "Initial Ecru firmware release."

for n in {1..8}; do
    change software/custom/lights.h "$n" "Follow-up $n"
done
notes=$(bash "$script" HEAD "$up" fp '' <(printf -- '- Built commit: %s\n- 1541ultimate source: GideonZ/1541ultimate@%s\n' "$built" "$up"))
has "Follow-up 8"
lacks "Follow-up 2"
has "2 more in the full comparison."

echo "release_notes_test: OK"
