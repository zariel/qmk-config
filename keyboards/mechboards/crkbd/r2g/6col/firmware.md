# Corne bootloader and firmware

The [board notes](README.md) identify the physical keyboard and record its
firmware status. Upstream QMK provides bootloader entry through `QK_BOOT` and
per-half Bootmagic. The original Vial firmware has a separate application-based
entry procedure. All of these routes enter the RP2040 ROM bootloader, where
picotool can read or write UF2 images.

[Board overview](README.md) · [Backups and restoration](../../../../../backups/README.md)

## Enter the bootloader

### Upstream QMK

With both halves linked, use the sequence for the firmware **already running
on the USB-connected half**. Both sequences invoke `QK_BOOT` on that half
without resetting saved settings.

- **Earlier firmware with WPM and RGB screens** — Hold NAV and SYM and press
  the bottom outer-left key. This sequence was verified with USB connected to
  the left half on November 15, 2026. Use it when upgrading from that layout.
- **Source keymap with TYPE and GAME banners** — Hold NAV and SYM, then
  hold J. Check that SYSTEM appears and tap B while holding all three keys.
  Releasing either thumb disarms SYSTEM. This entry sequence still needs
  verification on hardware.

For entry on a half independently of the split link:

1. Disconnect the computer's USB cable and the inter-half link.
2. Connect the left half to the computer while holding its physical Q key,
   or the right half while holding its physical P key.
3. Release the key when the half appears as `RPI-RP2`.

This is Bootmagic. It resets saved settings to firmware defaults, so preserve
existing settings before using it for a backup. It runs early in QMK startup,
but still depends on working firmware and key scanning. Physical BOOTSEL access
or SWD is needed for recovery if the flashed firmware cannot reach this point.

Both standalone Bootmagic paths were verified on the initial upstream QMK
0.34.8 installation on November 15, 2026. Each device's program was read back and
verified against the selected UF2 after its Bootmagic test.

### Original Vial firmware

The following Vial unlock and reboot commands were exercised on both original
halves on November 15, 2026. They do not clear EEPROM. This procedure applies
when the original Vial firmware is running, including after restoring its backup.

1. Disconnect the computer's USB cable before changing connections.
2. For the left half, connect its host USB port to the computer. For the right
   half, first connect the halves with their USB-C link, then connect the right
   half's host port to the computer. The left half must be connected to provide
   the unlock keys for the right half.
3. Open [Vial](https://vial.rocks/) in a browser with WebHID support, or use the
   [desktop client](https://get.vial.today/), and select the Corne.
4. Choose **Security > Reboot to bootloader**. When prompted, hold the physical
   Q and W positions on the left half until the unlock completes, then release
   them. Use the running firmware's highlighted unlock positions if they differ.
5. Confirm that the USB-connected half appears as an `RPI-RP2` drive. Identify
   it before reading or writing flash:

   ```sh
   nix shell nixpkgs#picotool -c picotool info -a
   ```

   Match its flash ID against the [board identity table](README.md#observed-identity).
   Connect only one host USB cable so the target is unambiguous.

Q and W are held while the keyboard is already running and Vial is requesting
an unlock. Holding Q on the left half or P on the right while plugging in uses
Bootmagic, which can clear persistent settings before a backup. Avoid Bootmagic
when preserving existing state.

### Identify the target and leave the bootloader

For either firmware, use `picotool info -a` through the Nix shell to identify
the target by flash ID before reading or writing. The manufacturer's
hardware-button instructions have not been verified on this assembled unit.

To leave bootloader mode without installing anything:

```sh
nix shell nixpkgs#picotool -c picotool reboot
```

## Install replacement firmware

For a routine keymap update on upstream QMK, with unchanged recovery behavior:

```sh
nix develop -c make flash
```

This builds, then asks for each half's bootloader in turn through `QK_BOOT`. It
identifies halves by flash ID, saves and verifies both before writing either,
and verifies both writes. It needs no typing once started, and takes three
bootloader entries. Snapshots and logs go to a new directory under `backups/`.
Check the changed bindings on the keyboard afterwards. For first installation or
changes to recovery behavior, follow the manual steps below.

Before installing, verify that the image targets this exact board, provides
independent bootloader entry on each half, and matches the intended layout and
settings policy. Keep the source revision and build materials with the image.
Upstream QMK uses the compiled source keymap; Vial is not enabled.

1. [Back up and verify both halves](../../../../../backups/README.md#create-a-snapshot)
   before overwriting either one.
2. Start with the left half so its local unlock keys remain available if the
   firmware versions cannot communicate over the split link. Enter its
   bootloader using the procedure above and confirm its flash ID. From the
   repository root, load the selected image and verify the written bytes:

   ```sh
   nix shell nixpkgs#picotool -c picotool load -v mechboards_crkbd_r2g_6col_chris.uf2
   nix shell nixpkgs#picotool -c picotool reboot
   ```

   These commands overwrite firmware. The filename identifies the build target;
   inspect the selected build and its bootloader configuration before running them.
3. Check that the left half returns as a keyboard. When establishing or changing
   recovery behavior, reconnect that half alone while holding Q, confirm
   `RPI-RP2`, verify the image with `picotool verify`, then reboot. Repeat
   installation for the right half using the same image; its independent
   Bootmagic key is P. For routine keymap updates with unchanged recovery
   behavior, verify the writes and changed bindings without repeating previously
   completed recovery tests.
4. Disconnect the computer's USB cable, reconnect the inter-half link if needed,
   then reconnect USB to the computer.
5. Check typing on both halves, the intended NAV/SYM/FN behavior, one-shot
   modifiers, RGB, and displays as relevant to the change. If bootloader entry
   changed, exercise `QK_BOOT` from SYSTEM with each half connected to USB
   in turn and return to application mode. Confirm that both halves restart
   in TYPE with their saved lighting settings.

Flash verification confirms the written image. It does not establish working
split communication, key behavior, or a usable recovery path; check those on
the keyboard.
