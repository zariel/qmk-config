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
| FN | Hold NAV and SYM in either order | F1–F12, screenshots, MangoHud, GAME toggle and access to SYSTEM |
| GAME | Tap G on FN to enter or leave | Ordinary Ctrl, Shift and Alt with combos disabled |
| NUM | Hold NAV in GAME | NAV digits and navigation with A/S/D/F and Escape on G |
| SYSTEM | Hold J on FN | RGB settings and [bootloader entry](../../firmware.md#upstream-qmk) |

## Using one-shot modifiers

For Command+T on a Mac or Super+T on Linux, press NAV with the left middle
thumb, then tap D. Release NAV and D in either order before pressing T.
If you keep NAV held, T still sends 5.

| NAV key | A | S | D | F | G |
| --- | --- | --- | --- | --- | --- |
| Action | Alt/Option | Ctrl | Super/Command | Shift | Caps Word |

To combine modifiers, tap S then D while holding NAV. Release NAV and
press L for Ctrl+Super+L. To repeat a modified arrow, keep NAV and the
modifier held while tapping H, J, K or L.

The USB-connected screen shows the modifier positions while NAV is active.
`next` means the next key will use that modifier, `held` means it's down,
and `lock` means it stays active until you tap that modifier again. A queued
modifier expires after five seconds. Five taps lock it. The screen also
shows when Caps Word is on. The other screen lists shortcuts for the current
layer. Both show the current mode even while a layer is held.

## Gaming and function keys

Hold both middle thumb keys and tap G. The **GAME** banner stays visible on
both displays. Enabled RGB lighting turns amber at the configured brightness.
Repeat the chord to return to **TYPE** and the normal effect. The mode and
amber lighting are temporary. Powering up starts in TYPE.

Entering GAME clears queued and locked modifiers and Caps Word. The outer
left Ctrl and Shift keys act as ordinary held modifiers. The left outer
thumb becomes Left Alt for leaning. The middle thumbs, Space and Enter
keep their usual functions. All BASE combos are off.

Hold the left middle thumb for NUM. Q W E R T send 1 2 3 4 5 and Z X C V B
send 6 7 8 9 0. A S D F still send letters and G sends Escape. Release the
thumb before pressing W to start moving forward. In Ready or Not, keep
the right hand on the mouse to open the command menu with middle click
and choose orders with the left hand.

In either mode, FN puts F1–F10 on Q through P and F11/F12 on A/S.
FN+D sends Left Shift+F9 for MangoHud's FPS limit. FN+F sends Left
Shift+F10 to cycle presets. Both require the matching MangoHud settings
on the host.

For screenshots, hold both middle thumbs and tap one of the following keys.
You can release the thumbs before selecting the region.

- **Period** sends Print Screen, which opens the screenshot picker in niri.
- **Slash** sends Control+Shift+Command+4 on the Mac. Drag to select a
  region and macOS copies it to the clipboard.

On SYSTEM, L toggles RGB and K selects the next effect. W/E/R increase
hue, saturation and brightness. X/C/V decrease them. Use TYPE to see
the normal effect while adjusting it. Release J or either thumb to leave
SYSTEM.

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

![The seven Corne layers in physical key order](layers.svg)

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

Arrows follow H/J/K/L ordering. The right
outer thumb falls through to dedicated Backspace. NAV's symbols sit on the
right hand, opposite the thumb that holds the layer.

SYM keeps the digits, arithmetic and comparison operators, round and square
brackets, comma, dot, slash and colon together, and the thumbs fall through to
Space, Enter and Backspace. Addresses, versions, lists and arithmetic can
therefore be typed without leaving the layer. The left outer
thumb and bottom outer-left key retain the current mode's modifiers.
Tap F for equals or hold it for Shift. You can release SYM before
lifting F without typing a stray F.

FN is active only while both NAV and SYM are held. Releasing either thumb
returns to the remaining layer. Releasing both returns to typing or gaming
according to the selected mode. The tap-hold term is 200 ms.

