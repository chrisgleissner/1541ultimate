#!/usr/bin/env bash
# usage: release_notes.sh <tag> <built-commit> <upstream-commit> <fingerprint> <release-folder> [previous-notes-file]
#
# Prints the notes of an Ecru release in Markdown: what changed since the previous
# release, in the words of the pull requests and commits, then what Ecru adds to
# 1541ultimate, taken from the README so the two never disagree. Run it from the
# root of a checkout that holds both commits and the previous release's commits.
#
# The previous notes give the previous built and upstream commits through the lines
# "Built commit: <sha>" and "GideonZ/1541ultimate@<sha>", which these notes repeat.
set -euo pipefail

tag=$1 built=$2 upstream=$3 fingerprint=$4 files=$5 previous=${6:-}
repo=${GITHUB_REPOSITORY:-chrisgleissner/ecru}
web="https://github.com/$repo"
upstream_web="https://github.com/GideonZ/1541ultimate"
max=40

prev_built= prev_upstream=
if [ -n "$previous" ] && [ -r "$previous" ]; then
    prev_notes=$(tr -d '\r' <"$previous")
    prev_built=$(sed -n 's/.*Built commit: `\{0,1\}\([0-9a-f]\{40\}\).*/\1/p' <<<"$prev_notes" | head -1)
    prev_upstream=$(sed -n 's/.*GideonZ\/1541ultimate@\([0-9a-f]\{40\}\).*/\1/p' <<<"$prev_notes" | head -1)
fi
known() { [ -n "$1" ] && git cat-file -e "$1^{commit}" 2>/dev/null && git merge-base --is-ancestor "$1" "$2"; }

# One line per change, newest first, at most $max. Pull request merges show the
# pull request's title, which GitHub stores as the first line of the body. Options
# for git log come before "--", paths after it. A "#123" names an upstream issue,
# not one of this repository, and an "@name" must not notify anyone.
list() {
    local base=$1 head=$2 link=$3; shift 3
    local opts=() paths=()
    while [ $# -gt 0 ] && [ "$1" != "--" ]; do opts+=("$1"); shift; done
    [ $# -gt 0 ] && shift
    paths=("$@")
    git log --format='%H%x09%s%x09%b%x1e' "${opts[@]}" "$base..$head" -- "${paths[@]}" | tr -d '\r' |
        awk -v RS='\036' -F'\t' -v max="$max" -v link="$link" '
            NF < 2 { next }
            {
                sub(/^\n+/, "", $1); split($3, body, "\n"); line = $2
                if (match($2, /^Merge pull request #[0-9]+/)) {
                    n = substr($2, 21, RLENGTH - 20)
                    line = (body[1] != "" ? body[1] : $2)
                    if (link != "") line = line " ([PR " n "](" link "/pull/" n "))"
                }
                if (++count <= max) print "- " line
            }
            END { if (count > max) print "- and " count - max " more" }' |
        sed -E -e 's/(^|[^A-Za-z0-9/])#([0-9]+)/\1GideonZ\/1541ultimate#\2/g' \
               -e 's/(^|[^A-Za-z0-9`])@([A-Za-z0-9-]+)/\1`@\2`/g'
}

echo "**Raw, nightly firmware for the C64 Ultimate.** This build is the open-source 1541ultimate"
echo "firmware with Ecru's quality-of-life additions, built for the C64 Ultimate."
echo
echo "## What's new in this build"
echo
if known "$prev_upstream" "$upstream" && known "$prev_built" "$built"; then
    from_upstream=$(list "$prev_upstream" "$upstream" "$upstream_web" --first-parent)
    # Only Ecru commits that change the firmware: the same paths the fingerprint counts.
    from_ecru=$(list "$prev_built" "$built" "" --no-merges "^$upstream" -- . \
        ':!.github' ':!doc' ':!tests' ':!target/pc' ':!software/test' ':!software/custom/ci' \
        ':!software/custom/tests' ':!software/*/tests' ':!*.md')
    if [ -n "$from_upstream" ]; then
        echo "**From 1541ultimate**"
        echo
        echo "$from_upstream"
        echo
    fi
    if [ -n "$from_ecru" ]; then
        echo "**In Ecru's own additions**"
        echo
        echo "$from_ecru"
        echo
    fi
    [ -n "$from_upstream$from_ecru" ] || { echo "Nothing visible changed since the previous build."; echo; }
    echo "[Every change since the previous build]($web/compare/$prev_built...$built)"
else
    echo "This is the first Ecru build."
fi
echo
echo "## What Ecru adds to 1541ultimate"
echo
sed -n '/<!-- ecru:features -->/,/<!-- \/ecru:features -->/{/<!--/d;p}' .github/README.md
echo
echo "Everything that differs from 1541ultimate, line by line: [1541ultimate → Ecru]($web/compare/${upstream:0:12}...${built:0:12})"
echo
echo "## Install"
echo
echo "Copy \`$tag.cfw\` to a USB stick, open the Ultimate menu on your C64 Ultimate, select the"
echo "file and choose **Run Update**. A machine that still runs Commodore firmware 1.0 or 1.1 takes"
echo "\`$tag.ue2\` instead. If the updater asks whether to reformat the Flash disk, answer **No**."
echo "When it is done, switch off at the power supply and on again. [Step by step]($web#installing-ecru)"
echo
echo "\`$tag-ultimate.bin\` is only for reviving a machine over JTAG, as the"
echo "[recovery guide]($web/blob/ecru/.github/docs/recovery.md) explains. It is not an update file."
echo
echo "## Please read before you install"
echo
echo "Ecru is unofficial: it is not made, endorsed or supported by Commodore International"
echo "Corporation or the 1541ultimate project. It is for the C64 Ultimate only, and this build was"
echo "made by a script without being installed on a machine first. Ecru is provided \"as is\","
echo "without warranty of any kind, and you install it entirely at your own risk; to the extent"
echo "permitted by applicable law, no liability is accepted for any damage, including a machine that"
echo "no longer starts or lost data ([GPL v3](https://www.gnu.org/licenses/gpl-3.0.html), sections 15"
echo "to 17). By installing it you agree to the [full notice]($web#before-you-install)."
echo "Should an update go wrong, a C64 Ultimate can be [brought back over JTAG]($web#if-an-update-goes-wrong)."
echo
echo "## Build details"
echo
echo "- Built commit: $built ([source]($web/tree/$built), cloned with its submodules)"
echo "- 1541ultimate source: GideonZ/1541ultimate@$upstream"
for f in "$files"/*; do
    echo "- SHA-256 of \`$(basename "$f")\`: \`$(sha256sum "$f" | cut -d' ' -f1)\`"
done
echo
echo "Firmware fingerprint: \`$fingerprint\`"
