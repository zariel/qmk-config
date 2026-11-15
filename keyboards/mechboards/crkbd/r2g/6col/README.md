# Mechboards Corne Pro R2G

This is the user's 42-key Mechboards Corne Pro R2G, with RP2040 controllers
and a USB-C cable between its halves. The board supports RGB, LCD displays,
and optional encoders. Its QMK target is `mechboards/crkbd/r2g/6col`.
The upstream `crkbd/r2g` and `mechboards/crkbd/pro` targets describe different
hardware; do not substitute them based on the Corne name.

## Navigation

- [Bootloader entry and firmware installation](firmware.md)
- [Keymap and layer behavior](keymaps/chris/README.md)
- [Full flash backups and restoration](../../../../../backups/README.md)
- [Vendored board support and licensing](../../../../../vendor/mechboards/README.md)
- [Repository build instructions](../../../../../README.md#build-locally)

## Physical connections

The USB-C connection between halves carries the board's split transport.
Treat it separately from the USB connection to the computer. Do not assume
that the inter-half socket is a host USB port just because both use USB-C.

Connect the halves before attaching the computer's USB cable. To change the
cabling, disconnect the computer's USB cable first. Either half can be the
USB-connected half; the same firmware image is used on both, with handedness
detected by hardware pin GP6.

No accessible physical reset or boot button was located on this assembled
keyboard during the November 15, 2026 backup. Manufacturer source documentation
describes a silver boot button under the PCB, but its location and accessibility
on this unit have not been confirmed. See the
[software entry procedures](firmware.md#enter-the-bootloader) for the running firmware.

## Observed identity

The following identifiers were read from the physical keyboard on November 15,
2026. The original Vial firmware's exact source revision was not established.

| Property | Observed value |
| --- | --- |
| USB vendor/product ID | `7171:0013` |
| USB product | `Mechboards Corne Pro R2G` |
| Original Vial USB serial | `vial:f64c2b3c` |
| Original Vial keyboard UID | `28 AA C5 DC 73 7D 11 66` |
| Original Vial protocol | 6 |
| Controller on each half | RP2040, revision B2 |
| Flash on each half | 2 MiB |
| Left flash ID | `0xE66550A1475F4323` |
| Right flash ID | `0xE66550A147898D23` |

The original Vial firmware reported the same USB serial and Vial UID on both
halves. The upstream QMK firmware reports a distinct USB serial beginning with
each half's flash ID. Use `picotool info -a` in bootloader mode to identify
the physical device before reading or writing flash.

## Installed firmware and repository build

On November 15, 2026, each half's original Vial firmware and persistent settings
were backed up in full and verified before either half was overwritten.
Snapshot files, verification logs, and device-specific restore notes remain
local under `backups/2026-11-15/`; see the
[backup directory policy](../../../../../backups/README.md).

The repository builds upstream QMK using [the source pin](../../../../../qmk.mk)
and [vendored hardware support](../../../../../vendor/mechboards/README.md).
Both halves were then flashed with upstream QMK **0.34.8**, revision
`ec8a1b6549a059cac1d284ec8b6377f63af75d05`, using this repository's `chris`
keymap. The installed UF2 has SHA-256
`5200b11022856531e5cbf0d912c16a4076d2c00dddc08e156b1512c87c7c298a`.
Both writes passed verification, and both halves enumerated as QMK keyboards.

This build has no VIA or Vial support. It provides a `QK_BOOT` key on FN and
Bootmagic on Q for the left half and P for the right. Each half's Bootmagic
entry was exercised independently with the split link disconnected after
installation, followed by another successful firmware readback verification.
The user selected these upstream QMK mechanisms for future updates.

With the halves linked and USB connected to the left, typing worked and the
NAV + SYM then `QK_BOOT` sequence entered the left half's ROM bootloader.
The keyboard was then rebooted to application mode. These update paths were
verified on the installed firmware, rather than inferred solely from the build.

The installed layout comes from the [source keymap](keymaps/chris/keymap.c).
Bootmagic was exercised during installation and reset persistent settings to
firmware defaults. The original saved Vial layout and settings remain in the
full flash backups; they are not active in this upstream build.

## Manufacturer references

- [R2G hardware source and bootloader notes](https://github.com/MechboardsLTD/vial-qmk/tree/1bf4f3183a8d05ef2ff1010a61740071bfa69139/keyboards/mechboards/crkbd/r2g)
- [Mechboards Vial bootloader entry guide](https://guides-mechboards.gitbook.io/guides/other-guides/vial-bootloader-entry)
