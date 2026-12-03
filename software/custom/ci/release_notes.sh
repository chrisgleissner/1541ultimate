#!/usr/bin/env bash
# usage: release_notes.sh <built-commit> <upstream-commit> <fingerprint> [previous-tag] [previous-notes-file]
# Summarize only the firmware changes since the last published release.
# The backticks in the parsing expressions are Markdown delimiters.
# shellcheck disable=SC2016
set -euo pipefail

built=$1 upstream=$2 fingerprint=$3 previous_tag=${4:-} previous=${5:-}
repo=${GITHUB_REPOSITORY:-chrisgleissner/ecru}
web="https://github.com/$repo"
upstream_web="https://github.com/GideonZ/1541ultimate"

prev_built='' prev_upstream=''
if [ -n "$previous_tag" ]; then
    prev_built=$(git rev-parse --verify --quiet "refs/tags/$previous_tag^{commit}" || true)
fi
if [ -n "$previous" ]; then
    # Older release bodies used both plain and bold labels, including with CRLFs.
    previous_body=$(cat "$previous")
    if [ -z "$prev_built" ]; then
        prev_built=$(sed -nE 's/^(- )?(\*\*)?Built commit:(\*\*)? `?([0-9a-f]{40})(`|[[:space:]]|$).*/\4/; T; p; q' <<<"$previous_body")
    fi
    prev_upstream=$(sed -nE 's/^(- )?(\*\*)?1541ultimate source:(\*\*)? `?GideonZ\/1541ultimate@([0-9a-f]{40})(`|[[:space:]]|$).*/\4/; T; p; q' <<<"$previous_body")
fi

# Keep these exclusions in step with firmware_fingerprint.sh.
firmware_paths=(
    .
    ':(exclude,top).github' ':(exclude,top)doc' ':(exclude,top)tests' ':(exclude,top)target/pc'
    ':(exclude,top)target/fpga/u2plus_ecp5'
    ':(exclude,top)software/test' ':(exclude,top)software/custom/ci' ':(exclude,top)software/custom/tests'
    ':(exclude,glob)software/*/**/tests/**' ':(exclude,glob)**/*.md'
    ':(exclude,top)AUTHORS.txt' ':(exclude,top)CONTRIBUTING.md' ':(exclude,top)README.txt'
    ':(exclude,top)changes.txt' ':(exclude,top)release_notes.txt' ':(exclude,top)run-tests'
    ':(exclude,top).gitignore' ':(exclude,top).clang-format' ':(exclude,top).dir-locals.el' ':(exclude,top).project'
)

known() { [ -n "$1" ] && git merge-base --is-ancestor "$1" "$2" 2>/dev/null; }

# Prefer PR titles where GitHub recorded one. Cap each list and link to the full
# comparison below. Show @names as text to avoid notifying people on each release.
list() {
    local link=$1
    shift
    git log --format='%s%x09%b%x1e' "$@" -- "${firmware_paths[@]}" | tr -d '\r' |
        awk -v RS='\036' -F'\t' -v max=6 -v link="$link" '
            NF {
                title = $1
                sub(/^\n+/, "", title)
                pr = ""
                if (match(title, /^Merge pull request #[0-9]+/)) {
                    pr = substr(title, 21, RLENGTH - 20)
                    split($2, body, "\n")
                    if (body[1] != "") title = body[1]
                } else if (match(title, / \(#[0-9]+\)$/)) {
                    pr = substr(title, RSTART + 3, RLENGTH - 4)
                    title = substr(title, 1, RSTART - 1)
                }
                if (title == "" || seen[title, pr]++) next
                if (pr != "") title = title " ([PR " pr "](" link "/pull/" pr "))"
                if (++count <= max) print "- " title
            }
            END { if (count > max) print "- " count - max " more in the full comparison." }' |
        sed -E 's/(^|[^A-Za-z0-9`])@([A-Za-z0-9-]+)/\1`@\2`/g'
}

echo "## Changes"
echo
if [ -z "$previous_tag$previous" ]; then
    echo "Initial Ecru firmware release."
    echo
else
    from_upstream='' from_ecru=''
    known "$prev_upstream" "$upstream" || prev_upstream=
    known "$prev_built" "$built" || prev_built=
    if [ -n "$prev_upstream" ]; then
        from_upstream=$(list "$upstream_web" --first-parent "$prev_upstream..$upstream" |
            sed -E 's/(^|[^A-Za-z0-9/])#([0-9]+)/\1GideonZ\/1541ultimate#\2/g')
    else
        echo "The previous upstream revision is unavailable for comparison."
        echo
    fi
    if [ -n "$prev_built" ]; then
        from_ecru=$(list "$web" --no-merges "$prev_built..$built" "^$upstream")
    else
        echo "The previous Ecru revision is unavailable for comparison."
        echo
    fi
    if [ -n "$from_upstream" ]; then
        printf '**1541ultimate**\n\n%s\n\n' "$from_upstream"
    fi
    if [ -n "$from_ecru" ]; then
        printf '**Ecru**\n\n%s\n\n' "$from_ecru"
    fi
    if [ -n "$prev_built" ] && [ -n "$prev_upstream" ] && [ -z "$from_upstream$from_ecru" ]; then
        echo "No firmware changes to list since the previous release."
        echo
    fi
    if [ -n "$prev_built" ] && [ "$prev_built" != "$built" ]; then
        echo "[Full comparison with the previous release]($web/compare/$prev_built...$built)"
        echo
    fi
fi
cat <<NOTES
Unofficial C64 Ultimate nightly build · [Install]($web#installing-ecru) · [JTAG recovery]($web#if-an-update-goes-wrong) · [Safety and warranty]($web#before-you-install) · [GPL v3]($web#licence)

## Build details

- Built commit: $built ([source with submodule references]($web/tree/$built))
- 1541ultimate source: GideonZ/1541ultimate@$upstream
- SHA-256 checksums and build provenance are in the build-info asset.

Firmware fingerprint: \`$fingerprint\`
NOTES
