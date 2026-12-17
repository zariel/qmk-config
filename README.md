# QMK keyboard configuration

This repository contains QMK keymaps and firmware build targets, using
[external userspace](https://docs.qmk.fm/newbs_external_userspace).
GitHub Actions builds the targets in [`qmk.json`](qmk.json) on pushes, pull
requests, and manual runs. Download the `Firmware` artifact from a successful
run of [Build firmware](https://github.com/Zariel/qmk-config/actions/workflows/build.yml).
Each artifact includes a `firmware-source.tar.gz` containing the corresponding
QMK tree, submodules, keymap, board support, font sources, licenses, and build
instructions.

## Keyboards

| Keyboard | Controller | QMK target | Keymap |
| --- | --- | --- | --- |
| [Mechboards Corne Pro R2G, 42 keys](keyboards/mechboards/crkbd/r2g/6col/README.md) | RP2040 | `mechboards/crkbd/r2g/6col` | [`chris`](keyboards/mechboards/crkbd/r2g/6col/keymaps/chris/README.md) |

- [Physical keyboard and observed identity](keyboards/mechboards/crkbd/r2g/6col/README.md)
- [Keymap and layers](keyboards/mechboards/crkbd/r2g/6col/keymaps/chris/README.md)
- [Bootloader and firmware installation](keyboards/mechboards/crkbd/r2g/6col/firmware.md)
- [Backups and restoration](backups/README.md)
- [Board support provenance](vendor/mechboards/README.md) and [display font](vendor/jetbrains-mono/README.md)

Builds use upstream QMK **0.35.2**, pinned in [`qmk.mk`](qmk.mk), with vendored
R2G hardware support. This build uses QMK's `QK_BOOT` and per-half Bootmagic
for software bootloader access, without VIA or Vial. See the
[firmware status](keyboards/mechboards/crkbd/r2g/6col/README.md#installed-firmware-and-repository-build)
and [update procedure](keyboards/mechboards/crkbd/r2g/6col/firmware.md)
before installing an image.

QMK publishes version tags and merges breaking changes from `develop` into
`master` on a roughly three-month cadence. Its default setup follows `master`;
this repository pins a tagged version and commit for repeatable builds. See
[QMK's release process](https://docs.qmk.fm/breaking_changes).

## Build locally

Enter the development shell from this repository:

```sh
nix develop
```

The locked flake provides QMK, its ARM and AVR compiler toolchains, Make,
flashing tools, Git, Python, and `lsusb` on Linux.

Set up the upstream firmware dependency once, using the same revision as CI:

```sh
make setup
```

This clones upstream QMK, checks out the pinned revision, and initializes its
submodules. If you have a Mechboards checkout at `qmk_firmware`, move it aside
before setup. Git commands run inside the separate firmware dependency; use
`jj` for this configuration repository. The checkout and build outputs are
ignored by version control.

Build all configured targets from this repository:

```sh
make build
```

The build checks the QMK revision and copies the vendored board support and
generated fonts into the firmware tree before compiling. The output is
`mechboards_crkbd_r2g_6col_chris.uf2` in this repository's root. Set `JOBS` to
control compiler parallelism, for example `make build JOBS=8`.

To create firmware and corresponding source downloads, as CI does:

```sh
make package
```

The files are written to `dist/`. To rebuild a downloaded source archive,
extract it, enter its root, run `nix develop path:.`, and run `make build`. The
archive already contains the complete QMK source and submodules, so skip
`make setup`.
Git metadata and build outputs are omitted from source archives; builds from
these archives use QMK's `SKIP_GIT` option.

For individual QMK commands after preparation:

```sh
export QMK_HOME="$PWD/qmk_firmware"
make prepare
qmk userspace-list
qmk compile -kb mechboards/crkbd/r2g/6col -km chris -j 4
```

QMK detects this userspace from `qmk.json` when you run commands here.

## Add a keyboard or update dependencies

Add a keymap under `keyboards/<target>/keymaps/<name>/`, then register it with:

```sh
export QMK_HOME="$PWD/qmk_firmware"
qmk userspace-add -kb <target> -km <name>
```

CI and `qmk userspace-compile` both read the resulting `qmk.json` target list.

To update the development tools, run `nix flake update nixpkgs`. To update QMK,
change the version and commit in `qmk.mk`, then run `make setup` and
`make package`. Local and CI builds share this pin and build procedure. Check
the QMK changelog and verify the resulting firmware on the keyboard before
accepting an update.

## Licensing

Original configuration, build scripts, and documentation in this repository
are covered by the [MIT license](LICENSE). The Mechboards board support and
local adaptations under `vendor/mechboards/` are covered by
[GPLv2](LICENSES/GPL-2.0.txt), with the option of later versions where their
SPDX headers specify `GPL-2.0-or-later`. Their original notices are retained.
JetBrains Mono font data is covered by its
[SIL Open Font License 1.1](vendor/jetbrains-mono/OFL.txt). QMK's generator
licenses the generated C wrappers under GPL-2.0-or-later while the font data
retains its original license.

The combined QMK firmware is distributed under GPLv2, with the applicable
third-party notices and corresponding source included in the `Firmware`
artifact. The MIT license does not replace the licenses of vendored code,
fonts, or QMK's dependencies.
