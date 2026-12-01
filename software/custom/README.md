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

## Firmware builds

`.github/workflows/ue2-firmware.yml` asks upstream for its master commit every
hour. It merges a new commit with this branch (`ci/merge_upstream.sh`), builds
`u64ii`, attaches `ue2-firmware-up-<upstream>-<built commit>.zip` to the run and,
when the build succeeded, pushes the merge to `ue2-on-c64u`. Pull before you
commit to the branch.

- The branch keeps its own `.github/workflows`; upstream workflow changes are not
  merged. GitHub does not let the workflow token push them.
- A merge conflict fails one run, which names the files. Merge upstream master by
  hand, resolve and push.
- A commit that fails to build three times waits for a manual run with `force`.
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
