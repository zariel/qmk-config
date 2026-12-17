# Chris's Corne keymap

[Board overview](../../README.md) · [Firmware and bootloader](../../firmware.md)

[`keymap.c`](keymap.c) is the editable layout, arranged in physical order:
three rows across both halves and six thumb keys. This keyboard has 42 keys
and no encoders; encoder rotation and switch scanning are disabled.

The base layer keeps the dedicated Tab, one-shot Control, Pipe, Quote, and
Escape bindings from the [historical Vial export](../../../../../../../backups/corne.vil).
NAV remains a hold-only thumb key. The export is a historical reference, not a
verified copy of all live settings. Upstream QMK builds use this source keymap.

The other layers incorporate bindings from the adjacent `zmk-config`
repository's TOTEM keymap. The Corne retains all 42 keys and its RGB controls.

| Layer | Access | Contents |
| --- | --- | --- |
| BASE | Default | QWERTY, one-shot Ctrl/Shift/GUI, six thumb keys |
| NAV | Hold the left middle thumb | Left-hand numbers, one-shot modifiers, arrows, navigation, Caps Word, braces and occasional symbols |
| SYM | Hold the right middle thumb | Numbers, operators, brackets, Shift/equals mod-tap |
| FN | Hold NAV and SYM together, in either order | F1–F12, RGB, media, brightness, screenshots, bootloader, reset |

## Combos

Press both keys together on BASE. The original keys remain available.

| Keys | Action |
| --- | --- |
| F + J | One-shot Shift |
| D + K | Escape |
| X + C | Copy |
| C + V | Paste |
| Comma + Dot | `~/` |

When QMK detects macOS or iOS, the combos send Command + C and Command + V.
On other hosts they send Ctrl + Insert to copy and Shift + Insert to paste.
Some terminals bind Shift + Insert to the primary selection. To paste the
clipboard there, bind Shift + Insert to the terminal's clipboard paste action.

## Host keyboard layout

Use an English (UK) host keyboard layout (`gb`, often shown as `en_GB`). The
keymap uses QMK's `keymap_uk.h` aliases for symbols whose USB keycodes differ
from US layouts.

- Pipe (`|`): SYM + L, or the base-layer outer top-right key, immediately to
  the right of P.
- Backslash (`\`): SYM + Escape. Adding Shift produces pipe.
- Hash (`#`): SYM's outer top-right key; adding Shift produces tilde (`~`).
- Home path (`~/`): press Comma and Dot together on BASE.
- Plus (`+`): SYM + G; at (`@`): SYM + B.
- Caret (`^`), braces (`{ }`) and percent (`%`): NAV + Y, U, I, O.
- Grave (`` ` ``): SYM + Tab, left of 1, or NAV + Semicolon; question mark
  (`?`): NAV + Slash.
- Double quote (`"`): SYM + the outer-right home-row key (Quote on BASE).
  Shift + 2 also produces `"`.
- Pound (`£`): Shift + 3 on SYM;
  Shift + Quote produces `@` with a UK host layout.

These bindings require the UK-symbol firmware build to be flashed; changing
the host layout alone does not update an already installed keymap.

## Layer diagrams

![BASE, NAV, SYM, and FN layers in the Corne's physical key arrangement](layers.svg)

`▽` falls through to an active lower layer; `—` disables the key. Small labels
below a key indicate its hold behavior or a one-shot modifier.
Symbols use UK keycode legends and require the matching host keyboard layout.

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

Hold NAV and press Q W E R T for 1 2 3 4 5 or Z X C V B for 6 7 8 9 0.
These send the same number-row keys as SYM so the right hand can stay on
the mouse. Release NAV to use the letters again.

NAV's left home row provides one-shot Alt, Control, GUI, and Shift on A, S, D,
and F, followed by Caps Word on G. Arrows follow H/J/K/L ordering. The right
outer thumb falls through to dedicated Backspace. NAV's symbols sit on the
right hand, opposite the thumb that holds the layer.

SYM keeps the digits, arithmetic and comparison operators, round and square
brackets, comma, dot, slash and colon together, and the thumbs fall through to
Space, Enter and Backspace. Addresses, versions, lists and arithmetic can
therefore be typed without leaving the layer. The left outer
thumb falls through to one-shot GUI, keeping Command/Super shortcuts available.
One-shot Shift remains on the outer-left bottom key, and Equal still acts as
Shift while held.

FN is active only while both NAV and SYM are held. Releasing either thumb
returns to the remaining layer; releasing both returns to BASE.

`Mac Shot` sends Command+Shift+4; `Print` sends Print Screen. The media and
brightness bindings use standard HID consumer controls. Bootloader and reset
occupy the guarded bottom outer positions. RGB controls use positions available
on this wired board in place of TOTEM's Bluetooth profile and output controls.

Tap-hold timing remains 200 ms; one-shot modifiers expire after 5 seconds and
lock after five taps. These values come from the Vial settings. The export's
175 ms value is its disabled Auto Shift timeout, not the tap-hold term.

