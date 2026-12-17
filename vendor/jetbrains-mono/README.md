# JetBrains Mono display fonts

The Corne uses JetBrains Mono Medium at 16 px for labels and Bold at 24 px
for headings. The 10-pixel cells in the body font fit the longest 13-character
shortcuts on the 135-pixel display. Quantum Painter uses 16 brightness levels
for antialiasing.

The unmodified [TrueType files](https://github.com/JetBrains/JetBrainsMono/tree/cd5227bd1f61dff3bbd6c814ceaf7ffd95e947d9/fonts/ttf)
come from [JetBrains Mono v2.304](https://github.com/JetBrains/JetBrainsMono/releases/tag/v2.304).
Copyright 2020 The JetBrains Mono Project Authors.
The [SIL Open Font License 1.1](OFL.txt) covers the fonts and generated glyph
data. QMK's generated C wrappers retain their GPL-2.0-or-later notice.

## Regeneration

Run these commands from the repository root in `nix develop` after `make setup`.
The PNGs contain the ASCII glyphs. `make prepare` copies the resulting C and
header files into the R2G board's `qp_font/` directory.

```sh
export QMK_HOME="$PWD/qmk_firmware"
for size in 16 24; do
    weight=Medium
    if [ "$size" = 24 ]; then weight=Bold; fi
    qmk painter-make-font-image \
        -f "vendor/jetbrains-mono/JetBrainsMono-$weight.ttf" -s "$size" \
        -o "vendor/jetbrains-mono/generated/jetbrains$size.png"
    qmk painter-convert-font-image \
        -i "vendor/jetbrains-mono/generated/jetbrains$size.png" \
        -f mono16 -o vendor/jetbrains-mono/generated
done
```
