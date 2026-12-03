<p align="center">
  <a href="https://chrisgleissner.github.io/ecru/">
    <picture>
      <source media="(prefers-color-scheme: dark)" srcset="assets/ecru-logo-dark.svg">
      <img src="assets/ecru-logo-light.svg" alt="Ecru" width="380">
    </picture>
  </a>
</p>

<p align="center"><strong>Raw, nightly firmware for the C64 Ultimate.</strong></p>

<p align="center">
  <a href="https://github.com/chrisgleissner/ecru/releases/latest"><img alt="Latest release" src="https://img.shields.io/github/v/release/chrisgleissner/ecru?label=latest&color=9C865A"></a>
  <a href="https://github.com/chrisgleissner/ecru/actions/workflows/nightly.yml"><img alt="Nightly build" src="https://img.shields.io/github/actions/workflow/status/chrisgleissner/ecru/nightly.yml?branch=ecru&label=nightly"></a>
  <a href="#licence"><img alt="Licence: GPL v3" src="https://img.shields.io/badge/licence-GPL%20v3-9C865A"></a>
</p>

Welcome to Ecru. If you would like your C64 Ultimate to run the newest firmware rather than
wait for the next official release, you are in the right place.

Ecru is the open-source [1541ultimate firmware](https://github.com/GideonZ/1541ultimate), built
for the C64 Ultimate every night, with a few small touches that make everyday use a little
nicer. When a fix or a feature lands in the source, it is on its way to your machine that same
evening.

**[Download the latest build](https://github.com/chrisgleissner/ecru/releases/latest)** ·
[Visit the website](https://chrisgleissner.github.io/ecru/) ·
[Please read before you install](#before-you-install)

## Why "Ecru"?

Ecru (say *AY-kroo*) is French for *raw*. It is the soft, natural shade of unbleached linen, and
very nearly the beige of the C64C, the computer where my own adventure began. To me it is the
colour of simple, unpretentious engineering fun, and that is what this firmware sets out to be:
close to its roots, lightly refined, and built fresh every night.

The moon in the logo stands for those nightly builds. The little square beside it is the cursor
that blinks after `READY.`, waiting for you to begin.

## What you get

- **Always up to date.** Every evening Ecru picks up the latest 1541ultimate source. Whenever
  something in the firmware has changed, a new build appears the same night.
- **Online search, your way.** In the search window, press <kbd>C=</kbd>+<kbd>W</kbd> to switch
  between Assembly64, CommoServe and an Assembly64-compatible server of your own.
- **A SID player you can steer.** Hold <kbd>←</kbd> or <kbd>cursor right</kbd> to fast-forward,
  and press <kbd>,</kbd> or <kbd>Shift</kbd>+<kbd>cursor left</kbd> to rewind. Each tune plays in
  its own video standard, PAL or NTSC, and your own setting comes back when it ends.
- **Case and keyboard lighting.** Choose from Off, Fixed Color, SID Music, Rainbow, Rainbow
  Sparkle, Sparkle, Default and Programmatic. SID Music lets the three voices of your SID paint
  the LEDs, and Programmatic hands every LED to your own C64 programs. The settings keep the names
  used by the stock firmware, so apps that talk to the REST API carry on working.
- **Everything else, just as you know it.** The menus, settings, file browser and REST API are
  those of the 1541ultimate firmware.

## Installing Ecru

It takes about five minutes.

1. Download `ecru-<date>.cfw` from the [latest release](https://github.com/chrisgleissner/ecru/releases/latest).
   If your C64 Ultimate still runs Commodore firmware 1.0 or 1.1, take `ecru-<date>.ue2` instead,
   just as Commodore's own update notes do.
2. Copy the file to a USB stick and plug the stick into your C64 Ultimate.
3. Open the Ultimate menu, find the file in the file browser and choose **Run Update**.
4. Follow the updater on the screen. If it asks whether to reformat the Flash disk, answer
   **No**: *Yes* would erase the settings and files kept there.
5. When the updater says it is done, switch the machine off **at the power supply**, then on
   again.

Please keep the power on while the updater is writing to flash. Should you ever want to go
back, install the official C64 Ultimate update from Commodore in just the same way. If your
machine runs TRX64U-MultiCore, please read [Ecru and other firmware](#ecru-and-other-firmware)
first.

## Ecru and other firmware

Your C64 Ultimate can run several firmwares: Commodore's official one, the 1541ultimate firmware,
Ecru, the Spiffy and prkl patches, and TRX64U-MultiCore, which loads other machines. Each has its
strengths. **[Which firmware is right for you?](docs/firmware.md)** compares them side by side,
including which of them start under TRX64U-MultiCore.

## Before you install

Please take a moment to read this section. By installing Ecru, you agree to it.

- **Ecru is unofficial.** It is not made, endorsed or supported by Commodore International
  Corporation, and it is not an official release of the 1541ultimate project. Please do not ask
  either of them for help with Ecru; [open an issue here](https://github.com/chrisgleissner/ecru/issues)
  instead, and we will gladly take a look.
- **Builds are automatic.** Each release is built and published by a script, without first
  being installed on a machine. A nightly build may include changes that have not yet appeared
  in an official release.
- **For the C64 Ultimate only.** Please do not install Ecru on an Ultimate 64 Elite II or on
  any other device.
- **Your warranty.** Installing firmware that does not come from Commodore may affect the
  warranty or support that Commodore provides for your machine. If this matters to you, please
  check with Commodore first.
- **No warranty, no liability.** Ecru is free software, provided "as is", without warranty of
  any kind, express or implied, including the implied warranties of merchantability and fitness
  for a particular purpose. You install and use it entirely at your own risk. To the extent
  permitted by applicable law, nobody who wrote, built or distributed Ecru is liable for any
  damage, including a machine that no longer starts, lost data, or the cost of repair or recovery
  ([GPL v3](https://www.gnu.org/licenses/gpl-3.0.html), sections 15 to 17).

## If an update goes wrong

Don't worry. A firmware update cannot change the chip's JTAG connection, the small door that
recovery uses, so a C64 Ultimate that no longer starts after an update can be brought back. Its
board has a JTAG header, P5. Through it, a PC loads a working FPGA image and firmware straight
into the machine, whatever is stored in its flash. From that working firmware you then install
a good update as usual. This is also how Ecru's own refinements are developed and tested.

All you need is a small USB adapter (an FT232H board or a USB-Blaster), a few jumper wires, a
screwdriver and an evening. The **[recovery guide](docs/recovery.md)** walks you through it step
by step, with photos, for Windows, macOS and Linux. Opening the case and working on the board is
at your own risk, like everything else here.

## How Ecru is made

- Every day at 20:00 UK time, a [GitHub workflow](https://github.com/chrisgleissner/ecru/actions/workflows/nightly.yml)
  merges the latest 1541ultimate source into the `ecru` branch.
- It releases a new build only when something that goes into the firmware has changed. A day
  with only documentation or test changes brings no release.
- The merge is pushed only once it has built, so the branch always builds.
- Each release summarizes firmware changes since the previous release and names the exact
  Ecru and 1541ultimate source commits. Its build-info asset records the build image, workflow
  run, and SHA-256 checksums of the firmware and recovery files.
- Ecru's own code lives in [`software/custom/`](https://github.com/chrisgleissner/ecru/tree/ecru/software/custom)
  and joins the 1541ultimate source through one-line hooks. You can see every difference in a
  single view: [1541ultimate → Ecru](https://github.com/chrisgleissner/ecru/compare/master...ecru).

## Building it yourself

All you need is Git and Docker. The build uses the same toolchain image as the nightly workflow.

```bash
git clone --recurse-submodules --branch ecru https://github.com/chrisgleissner/ecru.git
cd ecru
docker run --rm --entrypoint bash -v "$PWD:/__w" -w /__w ghcr.io/gideonz/riscv:latest -c '
  git config --global --add safe.directory "*"
  . "$IDF_PATH/export.sh" >/dev/null
  make u64ii'
```

Your firmware is `update.ue2` in the checkout folder. `make -C software/custom/tests` runs
Ecru's own host tests.

## Licence

Ecru is free software under the [GNU General Public License v3](https://github.com/chrisgleissner/ecru/blob/ecru/LICENSE.txt),
just like the 1541ultimate firmware it is built from. Every release links to the exact source it
was built from.

The firmware image also contains parts that the GPL does not cover, such as ROM images and FPGA
bitstreams. They are distributed just as the 1541ultimate project distributes them, and they
remain the property of their owners.

Commodore, Commodore 64, C64 and C64 Ultimate are trademarks of their respective owners. They
appear here only to say which hardware Ecru runs on. Ecru is an independent, non-commercial
project and is not affiliated with Commodore International Corporation or the 1541ultimate
project.
