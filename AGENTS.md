# Repository guidance

## Tools and version control

- Use `jj` for this repository. Git commands in `Makefile` manage only the
  separate, ignored `qmk_firmware` dependency.
- Prefer `nix develop` for build tools. Use `nix run` or `nix shell` from
  `nixpkgs` for missing tools; picotool is available through
  `nix shell nixpkgs#picotool`.
- When a commit is requested, supply the complete message through stdin and
  pipe it through `format-commit-message`. Do not manually wrap prose or pass
  a multiline message as a command-line argument.
- Preserve unrelated working-copy changes. Do not commit or push unless asked.

## Source ownership

- Read the [board notes](keyboards/mechboards/crkbd/r2g/6col/README.md) before
  choosing firmware or operating the keyboard. Similar Corne target names
  describe different hardware.
- Edit the [keymap](keyboards/mechboards/crkbd/r2g/6col/keymaps/chris/) in this
  repository. `qmk_firmware` is a dependency and build workspace, not the
  authoritative location for changes.
- This Corne has 42 keys and no encoders. Keep the layout, diagrams, and input
  scanning consistent with that assembly.
- The host uses an English (UK) keyboard layout. Use QMK's UK keycode aliases
  for layout-dependent symbols and keep rendered legends consistent with them.
- Keep the QMK version and commit together in `qmk.mk`. Local and CI builds
  must use the same source pin and preparation steps.
- Keep board adaptations in `vendor/mechboards/`, with provenance and licensing
  in its README. Preserve the electrical matrix, split transport, handedness,
  display wiring, and encoder support unless the task explicitly changes them.

## Hardware operations

- A build or documentation request does not authorize flashing. Install firmware
  only when requested; the user selected upstream QMK with software bootloader
  access instead of requiring Vial.
- Replacement firmware must provide bootloader entry on each half independently.
  Use QMK's `QK_BOOT` for routine updates and per-half Bootmagic as a fallback.
  Verify entry on each physical half when establishing recovery behavior.
  Repeat recovery tests only when that behavior changes, a failure raises
  doubt, or the user requests them. Respect explicit limits on hardware tests.
  Do not equate a successful compile with working recovery on the device.
- Before overwriting either half, save and verify full flash backups of both
  halves. Match physical halves by their flash IDs; follow the
  [backup procedure](backups/README.md) and
  [bootloader instructions](keyboards/mechboards/crkbd/r2g/6col/firmware.md).
- Preserve settings during backup. Bootmagic resets EEPROM; use Vial's unlock
  and reboot procedure when backing up the original firmware. That firmware's
  right-half Vial unlock requires the left half for Q + W. Upstream QMK uses
  Q on the left or P on the right during USB connection, independently.
- Keep flash dumps, logs, and snapshot metadata local under `backups/`.
  Preserve `backups/corne.vil` as the tracked layout reference. Source archives
  must exclude local device snapshots even though Git ignores them.

## Documentation and verification

- Keep the root README focused on navigation and repository build commands.
  Put hardware and recovery guidance beside the board, layout guidance beside
  the keymap, backup guidance in `backups/`, and vendor details beside the
  vendored sources. Link between them instead of duplicating procedures.
- Distinguish source defaults, installed firmware, and observed device state.
  Date hardware observations; do not infer an installed source revision from
  a USB serial string.
- For firmware changes, use `make build` in the development shell and check
  the resulting target, version, and UF2 before installation. When installation
  is requested, verify the flashed data and changed behavior on both halves
  through actual device use. Retest bootloader entry when recovery behavior changes.
- For documentation and ignore changes, check relative links, ignore behavior,
  and source archive contents. Do not flash hardware or rebuild firmware just
  to validate prose.
