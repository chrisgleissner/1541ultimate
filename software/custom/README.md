# C64 Ultimate customizations

Code that this branch adds to the upstream firmware. Upstream files carry only an
`#include` or a one-line hook, so a merge of upstream master rarely conflicts.
`make -C software/custom/tests` checks that every hook is still in place and runs
the host tests; the workflow runs it on every build.

| Feature | Files here | Hooks in |
|---|---|---|
| Assembly64, CommoServe or custom search server, toggled with C=+W | `assembly_*`, `search_*`, `userif_config.h`, `ids.h` | `network/assembly.*`, `userinterface/` |
| SID player rewind and fast forward; on `u64ii`, the video standard of the tune while it plays | `sid_session_*`, `sid_override.h` (the player is in `6502/sidcrt`) | `io/c64/c64_subsys.cc`, `filetypes/filetype_sid.cc`, `u64/u64_config.cc` |
| Case and keyboard lighting | `lights*.h`, `case_layout.h`, `keyboard_layout.h`, `sid_activity.h` | `u64/led_strip.cc` |

## Firmware releases

Releases are unofficial builds without warranty (GPL v3); each release states this.

`.github/workflows/ue2-firmware.yml` runs every day at 20:00 (Europe/London). It
merges new upstream master commits into this branch (`ci/merge_upstream.sh`). If
anything that goes into the firmware differs from the latest release
(`ci/firmware_fingerprint.sh` ignores documentation, tests and CI files), it
builds `u64ii`, pushes the merge to `ue2-on-c64u` and publishes the release
`vanilla-<date>` with `vanilla-<date>.ue2`. A day without such a change gives no
release. Pull before you commit to the branch.

- The branch keeps its own `.github/workflows`; upstream workflow changes are not
  merged. GitHub does not let the workflow token push them.
- A merge conflict fails the run, which names the files. Merge upstream master by
  hand, resolve and push.
- Start the workflow by hand to release before 20:00.
- GitHub runs the schedule only while `ue2-on-c64u` is the default branch.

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
