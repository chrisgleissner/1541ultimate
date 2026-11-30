# C64 Ultimate customizations

Code that this branch adds to the upstream firmware. Upstream files carry only an
`#include` or a one-line hook, so a merge of upstream master rarely conflicts.
`make -C software/custom/tests` checks that every hook is still in place and runs
the host tests.

| Feature | Files here | Hooks in |
|---|---|---|
| Assembly64, CommoServe or custom search server, toggled with C=+W | `assembly_*`, `search_*`, `userif_config.h`, `ids.h` | `network/assembly.*`, `userinterface/` |
| SID player rewind and fast forward; video standard of the tune while it plays | `sid_session_*` (the player itself is in `6502/sidcrt`) | `io/c64/c64_subsys.cc`, `filetypes/filetype_sid.cc`, `u64/u64_config.cc` |
| Case and keyboard lighting | `lights*.h`, `case_layout.h`, `keyboard_layout.h`, `sid_activity.h` | `u64/led_strip.cc` |

## Firmware builds

`.github/workflows/ue2-firmware.yml` asks upstream for its master commit every
hour, merges it with this branch in the job, builds `u64ii` and attaches
`ue2-firmware-<commits>.zip` to the run. The merge is not pushed. When it
conflicts, the run fails and names the files; merge upstream master into this
branch and push. GitHub runs the schedule only while this branch is the
repository's default branch.

## Limits

- The firmware cannot tell a C64 Ultimate from an Ultimate 64 Elite II, so every
  `ue2` build drives the C64 Ultimate's case and keyboard LEDs. On an Elite II the
  upstream LED strip settings (type and length) are not offered.
- The shift lock LED (35) showed no light on the tested machine.
- A U64 setting saved while a tune plays also saves the tune's video standard and
  the turbo register setting.
