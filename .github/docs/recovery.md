# Bringing a C64 Ultimate back to life

If your C64 Ultimate no longer starts after a firmware update, don't despair. This guide shows
you, step by step, how to wake it up again with a small USB adapter and a few wires. You don't
need to be an engineer, just a little patience and a steady hand. Many people find it the most
satisfying evening they have spent with their machine.

> **Please read first.** Opening the case and connecting an adapter is at your own risk, as is
> everything else in Ecru (see [Before you install](../README.md#before-you-install)). Take your
> time, follow the steps in order, and check every wire twice.

## How it works

Deep inside every C64 Ultimate sits an FPGA, the chip that becomes the C64, and next to it a
small 10-pin connector labelled **P5**. Through P5, a PC can load a working "brain" (an FPGA
image) and a working firmware straight into the machine's memory. It does not matter what is
stored in the machine's flash at that moment: the machine simply runs what the PC gives it.

That working firmware is only borrowed. It lives in memory until you switch off, so trying it
cannot make anything worse. Once it runs, you install a good firmware update in the usual way,
and your C64 Ultimate starts on its own again.

## What you need

| | |
|---|---|
| **A JTAG adapter** | An [Adafruit FT232H board](https://www.adafruit.com/product/2264) is the best choice. Please avoid cheap FT232H copies. An Altera USB-Blaster or one of its clones works too, with the second route below. |
| **Five jumper wires** | Female to female, for the FT232H. The USB-Blaster plugs straight onto P5 and needs none. |
| **A USB cable** | To connect the adapter to your PC. |
| **A soldering iron** | The Adafruit board comes with loose pin strips that need to be soldered onto it. The C64 Ultimate's own P5 connector is already fitted. |
| **A Phillips PH2 screwdriver** | To open the case. |
| **A USB stick** | With the newest `ecru-<date>.ue2` and `ecru-<date>.cfw` from the [latest release](https://github.com/chrisgleissner/ecru/releases/latest) on it. |
| **A PC** | Windows, macOS or Linux for the first route; Linux for the second. |

![The Adafruit FT232H board](images/ft232h-adapter.jpg)

## Safety first

- **Unplug the power supply** before you fit or remove any wire. Some parts of the board stay
  powered while the supply is plugged in, even when the machine is switched off.
- **Never connect 3.3 V.** The Adafruit board cannot sense the machine's voltage, so only the
  five wires below are used.
- **Switch the Adafruit board's I2C switch off.** When it is on, two of the signal pins are
  joined and nothing works.
- **FT232H: power the adapter first.** Plug its USB cable into the PC *before* you switch the
  machine on, and never leave an unplugged adapter connected to P5 while the machine runs: it can
  upset the machine as it starts.
- **USB-Blaster: the opposite.** Unplug the Blaster's USB cable before you switch the machine on
  or off. With an active Blaster attached, a C64 Ultimate has been seen to stay dark at power-on.

## Step 1: connect the adapter

Unplug the power supply, open the case with the PH2 screwdriver and find P5, the black boxed
10-pin connector shown in the photo below.

| FT232H pin | Signal | P5 pin |
|---|---|---|
| D0 | TCK | 1 |
| D1 | TDI | 9 |
| D2 | TDO | 3 |
| D3 | TMS | 5 |
| GND | GND | 2 |

<p>
  <img src="images/p5-ft232h-wiring.jpg" alt="Five wires from the FT232H board to P5" width="420">
  <img src="images/p5-pinout.png" alt="P5 pin numbers: TCK 1, GND 2, TDO 3, VCC 4, TMS 5, TDI 9, GND 10" width="240">
</p>

A **USB-Blaster** plug has the same layout as P5 and goes straight on.

Check every wire once more. Then plug the adapter's USB cable into your PC, plug in the machine's
power supply, and switch the machine on.

## Step 2, route A: the recovery kit (Windows, macOS, Linux)

The simplest way. It works with the **FT232H** on boards with the **XC7A50T** chip, which the
kit's first line of output tells you about (see below). The kit comes from the 1541ultimate
project and is part of this repository:
[`recovery/u64ii`](https://github.com/chrisgleissner/ecru/tree/ecru/recovery/u64ii).

1. Download the repository as a ZIP from the
   [Ecru page on GitHub](https://github.com/chrisgleissner/ecru) (green **Code** button, then
   **Download ZIP**), unpack it and open the folder `recovery/u64ii`.
2. Install the kit once:
   - **Windows:** run `install.bat`. Then download [Zadig](https://zadig.akeo.ie/), choose the
     FT232H and set its driver to `libusb-win32`.
   - **macOS:** install [Homebrew](https://brew.sh/) if you don't have it, then run `./install.sh`
     in a terminal.
   - **Linux:** run `./install.sh` in a terminal. Log out and in again afterwards.
3. Start it: `run.bat` on Windows, `./run.sh` on macOS and Linux.
4. The kit prints `IDCODE (reset): ...` first. A value ending in **362C093** means an XC7A50T
   board: carry on. A value ending in **3631093** means an XC7A100T board: stop here and use
   route B. Nothing has been changed yet.
5. After a little while the machine wakes up with an older Ultimate firmware. You may see
   a brief `GURU MEDITATION` while it loads: ignore it. A text screen reading *"Welcome to the
   Ultimate-64! ... shipped without System ROMs"* is expected too. Carry on with step 3.

## Step 2, route B: 1541ultimate-tools (Linux, FT232H or USB-Blaster)

[1541ultimate-tools](https://github.com/chrisgleissner/1541ultimate-tools) works with both
adapters and both chip sizes. It runs on Linux.

1. Give your user access to the adapter once (for a USB-Blaster use `09fb` and `6001` instead):

   ```bash
   echo 'SUBSYSTEM=="usb", ATTR{idVendor}=="0403", ATTR{idProduct}=="6014", MODE="0666", TAG+="uaccess"' \
       | sudo tee /etc/udev/rules.d/99-ft232h.rules
   sudo udevadm control --reload-rules && sudo udevadm trigger
   ```

2. Fetch Ecru and the tools, and install the tools into Ecru:

   ```bash
   git clone --branch ecru https://github.com/chrisgleissner/ecru.git
   git clone https://github.com/chrisgleissner/1541ultimate-tools.git
   1541ultimate-tools/install.sh ecru
   cd ecru
   ```

3. Say hello to the board. This only reads and changes nothing:

   ```bash
   tooling/u64ii_jtag.sh probe                         # FT232H
   U64II_JTAG_URL=blaster tooling/u64ii_jtag.sh probe  # USB-Blaster
   ```

   `XC7A50T` or `XC7A100T` in the answer tells you which chip your board has. (Add
   `U64II_JTAG_URL=blaster` in front of every command below if you use a USB-Blaster.)

4. Wake the board up:
   - **XC7A50T:** `tooling/u64ii_jtag.sh recover` loads the 1541ultimate recovery kit, in about
     20 seconds. The screens are the same as in route A.
   - **XC7A100T:** download `ecru-<date>-ultimate.bin` from the
     [latest release](https://github.com/chrisgleissner/ecru/releases/latest) and run
     `tooling/u64ii_jtag.sh run --bin ecru-<date>-ultimate.bin`. It picks the FPGA image for
     your chip from this repository and loads the Ecru firmware with it.

## Step 3: install a good firmware

1. Plug in the USB stick.
2. Open the Ultimate menu and find the files in the file browser. After route A, or `recover` in
   route B, choose `ecru-<date>.ue2`: the recovery firmware is older and knows this kind of file.
   After `run` on an XC7A100T board, choose `ecru-<date>.cfw`. Then choose **Run Update**.
3. The updater asks a few questions on the screen. Answer **No** to *Reformat Flash Disk*: *Yes*
   would erase your settings and files. Leave the other questions at their default, **No**.
4. Wait for `Done!` and **PLEASE TURN OFF YOUR MACHINE**. Then pull the plug of the power supply:
   the machine's own power switch is not enough this time.
5. Remove the adapter, close the case, plug the power supply back in and switch on.

Welcome back. Your C64 Ultimate is running Ecru again.

## If something does not work

| What you see | What to do |
|---|---|
| `IDCODE` is `0x00000000` or `0xFFFFFFFF` | The machine is off, the GND or TDO wire is loose, or the I2C switch is on. |
| Windows cannot find the adapter | Set its driver to `libusb-win32` with Zadig. |
| Linux says *permission denied* | Add the access rule from route B, unplug the adapter and plug it in again. |
| `Virtual environment not found` | Run `install.sh` (or `install.bat`) first. |
| `verify failed` or `bypass delay` errors | A wire is loose or too long. Check the wiring and try again. |
| The picture rolls, or the machine stays dark at power-on | An FT232H was connected without its USB power, or a USB-Blaster was active. Unplug everything and start again from step 1. |
| `GURU MEDITATION` while the kit loads | Expected. Wait a moment. |
| "shipped without System ROMs" instead of BASIC | Expected with the recovery kit. Install the update as in step 3. |
| The machine does not switch off after the update | Pull the plug of the power supply. |

## Want to know more?

- [C64 Ultimate JTAG guide](https://github.com/chrisgleissner/1541ultimate-tools/blob/main/docs/c64u-jtag.md)
  in 1541ultimate-tools: every command, the full
  [recovery flow](https://github.com/chrisgleissner/1541ultimate-tools/blob/main/docs/c64u-jtag.md#recovery),
  [troubleshooting](https://github.com/chrisgleissner/1541ultimate-tools/blob/main/docs/c64u-jtag.md#troubleshooting),
  and how developers run new firmware from memory.
- [JTAG adapter checks](https://github.com/chrisgleissner/1541ultimate-tools/blob/main/docs/jtag-verify.md):
  test a new adapter before you connect it.
- [The recovery kit's own guide](https://github.com/GideonZ/1541ultimate/blob/master/recovery/u64ii/README.md)
  in the 1541ultimate project.

The photo and pin diagram on this page come from the 1541ultimate recovery kit.
