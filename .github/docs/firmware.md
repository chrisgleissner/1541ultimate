# Which firmware is right for you?

Your C64 Ultimate can run more than one firmware, and each was made with care by people who love
this machine. This page puts them side by side, plainly and fairly, so you can choose the one
that suits you. Everything here was checked against each project's own pages on 1 December 2026;
the projects move quickly, so their own pages always have the final word.

## At a glance

| Firmware | What it is | Made by | Updates |
|---|---|---|---|
| [Commodore firmware](#the-official-commodore-firmware) | The firmware your C64 Ultimate came with | Commodore International Corporation | Every few months |
| [1541ultimate](#1541ultimate) | The open-source firmware the others grew from | The 1541ultimate project | Continuous development, releases a few times a year |
| [Ecru](#ecru) | 1541ultimate, built nightly for the C64 Ultimate, with a few extras | The Ecru project | Nightly, whenever the source changes |
| [Spiffy](#spiffy) | A patch on Commodore firmware 1.1.0 | SpiffyCrew | Paused since April 2026 |
| [prkl](#prkl) | A patch on Commodore firmware 1.2.1, continuing Spiffy | jusii | Regular releases |
| [TRX64U-MultiCore](#trx64u-multicore) | A boot menu that loads other machines, from VIC-20 to Amiga | Jondalar | Frequent releases |

## The official Commodore firmware

The firmware that Commodore ships with the C64 Ultimate and the only one Commodore supports. It
includes Commodore's own touches, such as the case and keyboard lighting modes and CommoServe,
the file search that uses Commodore's own server. Releases so far: 1.0.0 (November 2025, also
known as version 3.14.0), 1.1.0 (March 2026), 1.2.0 (September 2026) and 1.2.1 (November 2026).

- **Install:** a ZIP from [commodore.net](https://www.commodore.net/downloads) with a `.ue2` and a
  `.cfw` file, installed with **Run Update**. Commodore's notes say that machines on 1.0 or 1.1 use
  the `.ue2` file, and machines on 1.2.0 or newer the `.cfw` file.
- **Good to know:** Commodore has said it will not block other firmware, but it does not offer
  free support, warranty service or replacement for machines damaged by firmware it did not
  make. Installing Commodore's update is also the way back from any of the firmwares below.

## 1541ultimate

The open-source firmware of the Ultimate family, from the 1541 Ultimate cartridges to the
Ultimate 64. It is the common root of this page: Commodore's first release carries its version
number, 3.14, and Ecru, Spiffy and prkl all build on its source. It is developed in the open under
the GNU GPL v3, with many contributors.

- **Where:** [github.com/GideonZ/1541ultimate](https://github.com/GideonZ/1541ultimate).
  Its published releases, on [ultimate64.com](https://ultimate64.com/Firmware), are made for the
  Ultimate 64 and Ultimate II family.

## Ecru

The 1541ultimate firmware, built for the C64 Ultimate every night, with a few quality-of-life
additions: a choice of online search servers, a SID player that can rewind and fast-forward, and
case and keyboard lighting. It is a complete firmware: the FPGA image (the hardware that becomes
the C64), the menu and drive software, and the Wi-Fi module's firmware. At the time of writing,
its FPGA image is byte for byte the one inside Commodore's 1.2.1.

- **Install:** `.cfw` or `.ue2` from the [latest release](https://github.com/chrisgleissner/ecru/releases/latest),
  with **Run Update**. See [Installing Ecru](../README.md#installing-ecru).
- **Good to know:** unofficial and built automatically each night, so you get new work early,
  before it has been tried as widely as an official release.

## Spiffy

An unofficial patch by SpiffyCrew, built on Commodore's 1.1.0 source. It added configurable
search servers, handy keyboard shortcuts (reset, reboot, power off), joystick control of the
menu and custom branding.

- **Install:** on a machine running Commodore 1.1.0, either a *kickstart* file that runs from
  memory and is gone after switching off, or a flash patch that stays.
- **Good to know:** paused since April 2026 and meant as a patch, not a competing firmware, in its
  makers' own words. [github.com/spiffycrew/Spiffy_Ultimate](https://github.com/spiffycrew/Spiffy_Ultimate)

## prkl

An unofficial patch by jusii that carries Spiffy forward onto Commodore's 1.2.1. It keeps Spiffy's
features and adds its own, such as a web page that shows the C64 screen, a data streams page, and
improvements for USB mouse and keyboard. It changes only the menu and drive software, so
Commodore's FPGA image, Wi-Fi firmware, ROMs and settings stay exactly as they are.

- **Install:** on a machine running Commodore 1.2.1, either a *SoftPatch* that runs from memory
  or a *FlashPatch* that stays. Both check first that the machine really runs 1.2.1.
- **Good to know:** tested on machines with the XC7A50T chip.
  [github.com/jusii/prkl_ultimate](https://github.com/jusii/prkl_ultimate)

## TRX64U-MultiCore

Something different: a boot menu that lives in flash and loads other machines from a USB stick or
SD card, such as the VIC-20, C128, Amiga, NES or ZX Spectrum, alongside the C64. Every core is
experimental, and the project describes itself as a hobby project without support. Your previous
firmware is kept and still starts at power-on unless you choose otherwise. Tested on C64 Ultimate
machines with the XC7A50T chip.

- **Where:** [github.com/Jondalar/TRX64U-MultiCore](https://github.com/Jondalar/TRX64U-MultiCore).
- Not to be confused with its siblings: [TRX64](https://github.com/Jondalar/TRX64) is a C64
  emulator for your computer, and [TRX64 Ultimate](https://github.com/Jondalar/TRX64-Ultimate) a
  separate firmware built for reverse engineering.

### Other firmware under MultiCore

MultiCore can start a complete firmware file, `.ue2` or `.cfw`, from its file browser: **A** adds
it to the boot menu and **S** starts it once. It runs until you switch off. Here is what works
with MultiCore 0.3.0-rc2, released 30 November 2026:

| Firmware | Starts under MultiCore? |
|---|---|
| Ecru | Expected to: its file passes MultiCore's checks in the same way as Commodore's 1.2.1, but it has not been tried on a machine yet. |
| 1541ultimate | Yes. Version 3.15a has been started on a machine. |
| Commodore 1.1.0 | Yes, and MultiCore can also write it back to flash. |
| Commodore 1.2.0 and 1.2.1 | Yes. Writing them back to flash is not offered yet. |
| Spiffy | Not directly: its files carry no FPGA image, which MultiCore needs. |
| prkl | Not directly, for the same reason. A prkl installation that was already in flash when MultiCore was installed has run as MultiCore's backup entry. A patch format for MultiCore is planned together with prkl's author. |

> **Careful with updates under MultiCore.** An updater or flash patch, including Ecru's, run
> inside a firmware that MultiCore started, writes to flash and can replace MultiCore itself. One
> machine needed a USB-Blaster afterwards. MultiCore's setting *Protect Flash from updates*
> prevents this; it is off by default. To install Ecru for good, follow MultiCore's own
> instructions for leaving MultiCore first.

## Choosing

- You want Commodore's support and warranty: stay with the **official firmware**.
- You want the newest open-source work on your C64 Ultimate as soon as it lands: try **Ecru**.
- You are happy with Commodore's 1.2.1 and want extras on top of it: have a look at **prkl**.
- You want to play with other machines on your C64 Ultimate: explore **TRX64U-MultiCore**.

Whichever you choose, the [recovery guide](recovery.md) brings a machine back if an update does
not go to plan.

## Sources

- Commodore: [downloads](https://www.commodore.net/downloads),
  [changelog 1.2.1](https://downloads.commodore-international.com/documentation/changelog-1.2.1.txt),
  [statement on community firmware, 15 April 2026](https://www.commodore.net/post/why-we-re-protecting-your-commodore-64-ultimate-fpga)
- [1541ultimate](https://github.com/GideonZ/1541ultimate) ·
  [Spiffy](https://github.com/spiffycrew/Spiffy_Ultimate) ·
  [prkl](https://github.com/jusii/prkl_ultimate) ·
  [TRX64U-MultiCore](https://github.com/Jondalar/TRX64U-MultiCore), manual chapters 9, 13 and 14
- [Community overview of C64 Ultimate modifications](https://c64u.org/dokuwiki/software_modifications_for_c64u)
