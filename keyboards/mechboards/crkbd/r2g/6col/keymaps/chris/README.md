# Chris's Corne keymap

[Board overview](../../README.md) · [Firmware and bootloader](../../firmware.md)

[`keymap.c`](keymap.c) is the editable layout, arranged in physical order:
three rows across both halves, six thumbs, then the two encoder presses.

The base layer keeps the dedicated Tab, one-shot Control, Pipe, Quote, and
Escape bindings from the [historical Vial export](../../../../../../../backups/corne.vil).
NAV remains a hold-only thumb key. The export is a historical reference, not a
verified copy of all live settings. The installed upstream QMK firmware uses
this source keymap.

The other layers incorporate bindings from the adjacent `zmk-config`
repository's TOTEM keymap. The Corne retains all 42 keys and its RGB controls.

| Layer | Access | Contents |
| --- | --- | --- |
| BASE | Default | QWERTY, one-shot Ctrl/Shift/GUI, six thumb keys |
| NAV | Hold the left middle thumb | Numbers, one-shot modifiers, arrows, navigation, Caps Word, Alt shortcuts |
| SYM | Hold the right middle thumb | Numbers, symbols, Shift/equals mod-tap |
| FN | Hold NAV and SYM together, in either order | F1–F12, RGB, media, brightness, screenshots, bootloader, reset |

## Layer diagrams

![BASE, NAV, SYM, and FN layers in the Corne's physical key arrangement](layers.svg)

`▽` falls through to an active lower layer; `—` disables the key. Small labels
below a key indicate its hold behavior or a one-shot modifier. The two central
keys are the optional encoder presses: A on the left and B on the right.
Symbols use US keycode legends; the host keyboard layout determines the
characters produced. Encoder rotation bindings are described below.

Regenerate the SVG after editing `keymap.c`. From the repository root:

```sh
nix develop -c make render
```

Run `make setup` first in a fresh checkout. Rendering uses QMK's `c2json`
export and the local board's physical layout with
[keymap-drawer](https://github.com/caksoylar/keymap-drawer). Presentation labels
and styling are configured in [`render.yaml`](render.yaml); bindings are read
from `keymap.c`. Commit the regenerated [`layers.svg`](layers.svg) with keymap
changes. Rendering does not compile or flash firmware.

## Layer behavior

NAV's left home row provides one-shot Control, Alt, GUI, and Shift on A, S, D,
and F, followed by Caps Word on G. Arrows follow H/J/K/L ordering. The right
outer thumb falls through to dedicated Backspace.

On SYM, Grave is on G and Quote is on the Semicolon position. The left outer
thumb falls through to one-shot GUI, keeping Command/Super shortcuts available.
One-shot Shift remains on the outer-left bottom key, and Equal still acts as
Shift while held.

FN is active only while both NAV and SYM are held. Releasing either thumb
returns to the remaining layer; releasing both returns to BASE.

`Mac Shot` sends Command+Shift+4; `Print` sends Print Screen. The media and
brightness bindings use standard HID consumer controls. Bootloader and reset
occupy the guarded bottom outer positions. RGB controls use positions available
on this wired board in place of TOTEM's Bluetooth profile and output controls.

The encoder map preserves left volume and right previous/next track, with
transparent bindings on the other layers. Encoder presses preserve `A` and `B`
on every layer, as recorded in the export.

Tap-hold timing remains 200 ms; one-shot modifiers expire after 5 seconds and
lock after five taps. These values come from the Vial settings. The export's
175 ms value is its disabled Auto Shift timeout, not the tap-hold term.

The host's keyboard layout determines the characters produced by symbol
keycodes.

