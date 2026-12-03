# Ecru's additions

The code Ecru adds to the 1541ultimate firmware. The user-facing description is in
[`.github/README.md`](../../.github/README.md). 1541ultimate files carry only an
`#include` or a one-line hook, so a merge of 1541ultimate master rarely conflicts.
`make -C software/custom/tests` checks that every hook is still in place and runs
the host tests; the workflow runs it on every build.

| Feature | Files here | Hooks in |
|---|---|---|
| Assembly64, CommoServe or custom search server, toggled with C=+W | `assembly_*`, `search_*`, `userif_config.h`, `ids.h` | `network/assembly.*`, `userinterface/` |
| SID player rewind and fast forward; on `u64ii`, the video standard of the tune while it plays | `sid_session_*`, `sid_override.h` (the player is in `6502/sidcrt`) | `io/c64/c64_subsys.cc`, `filetypes/filetype_sid.cc`, `u64/u64_config.cc` |
| Case and keyboard lighting | `lights*.h`, `case_layout.h`, `keyboard_layout.h`, `sid_activity.h` | `u64/led_strip.cc` |

When either lighting controller uses SID Music or Auto SID lighting, SID file
autoconfiguration prefers an available UltiSID engine. UltiSID exposes the voice
envelopes that drive reactive lighting. With reactive lighting disabled, SID
playback keeps its usual socket-first autoconfiguration order.

## Nightly releases

`.github/workflows/nightly.yml` runs every day at 03:00 (Europe/London). It
merges new 1541ultimate master commits into `ecru` (`ci/merge_upstream.sh`). If
anything that goes into the firmware differs from the latest release
(`ci/firmware_fingerprint.sh` ignores documentation, tests, CI files and the
U2+L FPGA project), it
builds `u64ii`, pushes the merge to `ecru` and publishes the release
`ecru-<date>` with `ecru-<date>.ue2`. A day without such a change gives no
release. Pull before you commit to the branch.

- `ci/release_notes.sh` summarizes the 1541ultimate and Ecru firmware changes
  since the previous published release. The release links to the installation
  and recovery guides. The build-info asset carries the checksums and provenance.
- The branch keeps its own `.github/workflows`; 1541ultimate workflow changes are
  not merged. GitHub does not let the workflow token push them.
- A merge conflict fails the run, which names the files. Merge 1541ultimate master
  by hand, resolve and push.
- Start the workflow by hand to release ahead of the nightly run. Its `release` input releases
  even when the firmware is unchanged, for example after a change to the release files.
- GitHub runs the schedule only while `ecru` is the default branch.
- `.github/workflows/pages.yml` publishes `.github/site` and `.github/assets` to
  GitHub Pages when either changes on `ecru`.

## Tests

`tests/e2e/io/c64/sid_seek_test.py` checks seeking on a device. It is not part of
`run-tests`; its packages are in `tests/requirements-custom.txt`.

## Limits

- The firmware cannot tell a C64 Ultimate from an Ultimate 64 Elite II, so every
  `ue2` build drives the C64 Ultimate's case and keyboard LEDs. On an Elite II the
  upstream LED strip settings (type and length) are not offered.
- The shift lock LED (35) showed no light on the tested machine.
- A U64 setting saved while a tune plays also saves the tune's video standard and
  the turbo register setting.
