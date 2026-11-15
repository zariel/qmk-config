# Keyboard backups

Full device snapshots belong here and stay local. Each snapshot can contain
firmware, saved keymaps, macros, and other persistent settings. Keep a separate
copy outside this checkout before deleting or replacing the workspace.

[Corne hardware](../keyboards/mechboards/crkbd/r2g/6col/README.md) ·
[Bootloader entry](../keyboards/mechboards/crkbd/r2g/6col/firmware.md#enter-the-bootloader)

## Directory policy

- `.gitkeep` preserves this directory in fresh clones.
- `README.md` documents backup and restore procedures.
- `corne.vil` is the tracked, historical Vial layout export used when creating
  the source keymap. It is not a full firmware backup or proof of live settings.
- Other files and directories are ignored. Put full flash dumps, checksums,
  capture logs, and device-specific notes in dated snapshot directories.

A fresh clone does not contain the device snapshots. The source packager
includes only the tracked reference export and directory documentation from
this folder; it excludes local snapshots independently of Git ignore rules.

## Create a snapshot

Run commands from the repository root. Choose a new directory for each backup
session; do not overwrite an earlier snapshot.

```sh
mkdir backups/YYYY-MM-DD
```

1. [Enter the left half's bootloader](../keyboards/mechboards/crkbd/r2g/6col/firmware.md#enter-the-bootloader)
   without clearing settings. Record the flash ID and size from `picotool info -a`
   in the snapshot notes.
2. Save and verify the complete flash:

   ```sh
   nix shell nixpkgs#picotool -c picotool save -a -v backups/YYYY-MM-DD/left-before.uf2
   ```

   Require successful verification before treating the backup as usable. `-a`
   includes persistent settings as well as the program; a layout export alone
   cannot restore the firmware. A 2 MiB flash produces a 4 MiB UF2 file.
3. Repeat for the right half, using `right-before.uf2`. With the original Vial
   firmware, entry requires the halves linked so Q and W on the left can unlock
   the right. With upstream QMK, use `QK_BOOT` with the halves linked to preserve
   settings. Its independent P Bootmagic fallback resets settings and is not
   suitable for capturing their unchanged state.
   Confirm a different flash ID so the same device is not backed up twice.
4. Record checksums in the snapshot directory:

   ```sh
   (cd backups/YYYY-MM-DD && sha256sum left-before.uf2 right-before.uf2 > SHA256SUMS)
   (cd backups/YYYY-MM-DD && sha256sum -c SHA256SUMS)
   ```

5. Record the date, physical half-to-file mapping, flash IDs, flash sizes, tool
   version, and verification results. Keep any capture logs beside the dumps.
6. If no installation follows, run `picotool reboot` through the same Nix shell
   to return the USB-connected half to its existing firmware. Confirm it
   returns as a keyboard, and check the interface expected for its firmware.

Both halves must have verified full backups before either is overwritten.
Checksums detect later file changes; they do not replace verification against
the original device during capture.

## Restore a snapshot

Restoring overwrites the selected half's complete flash, including firmware
and saved settings. Match each backup to its physical half using the recorded
flash ID. Bootloader access is required before these commands can run; the
   Vial procedure depends on working installed firmware and split transport;
   upstream QMK also provides per-half Bootmagic.

1. Verify the saved checksums with `sha256sum -c SHA256SUMS` in the snapshot
   directory.
2. Enter the target half's bootloader and check its flash ID with
   `picotool info -a` through the Nix shell.
3. From the repository root, load the corresponding backup and verify it:

   ```sh
   nix shell nixpkgs#picotool -c picotool load -v backups/YYYY-MM-DD/left-before.uf2
   nix shell nixpkgs#picotool -c picotool reboot
   ```

   Use `right-before.uf2` for the right half.
4. Check that the restored half returns as a keyboard and provides the interface
   expected for that snapshot (Vial for the original November 15 backups).
   Reconnect both halves and verify the saved layout and split operation.

The November 15, 2026 snapshots passed full-flash capture verification and UF2
structure checks. A restore has not been exercised; do not describe it as tested.
