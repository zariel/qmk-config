#include QMK_KEYBOARD_H
#include "display_lcd.h"
#include "chris.h"

bool rgb_matrix_indicators_user(void) {
    if (layer_state_is(GAME)) {
        // Tint the rendered frame only. Keep the saved effect and brightness.
        uint8_t brightness = rgb_matrix_get_val();
        rgb_matrix_set_color_all(brightness, brightness / 4, 0);
    }
    return true;
}

bool display_init_user(void) {
    return false;
}

// All strings are static. Skip unchanged rows to keep modifier updates
// from transferring the full surface over SPI on every press.
static void draw_row(uint8_t row, const char *label, const char *value) {
    static const char *labels[7], *values[7];
    if (labels[row] == label && values[row] == value) {
        return;
    }
    labels[row] = label;
    values[row] = value;

    uint16_t y = row * 34;
    uint8_t hue = layer_state_is(GAME) ? 16 : 125;
    uint8_t bg = row == 0 ? 160 : 0;
    qp_rect(surface, 0, y, LCD_WIDTH - 1, y + 33, hue, 255, bg, true);
    if (value) {
        qp_drawtext_recolor(surface, 3, y + 7, pixelify_18, label, 0, 0, *value ? 255 : 135, 0, 0, 0);
        if (*value) {
            qp_drawtext_recolor(surface, LCD_WIDTH - 3 - qp_textwidth(pixelify_18, value), y + 7, pixelify_18, value, 35, 210, 255, 0, 0, 0);
        }
    } else {
        painter_font_handle_t font = row < 2 ? pixelify_24 : pixelify_18;
        drawtext_centered_recolor(surface, 0, y + (row < 2 ? 4 : 7), LCD_WIDTH, font, label, 0, 0, 255, hue, 255, bg);
    }
}

static const char *modifier_state(uint8_t mask) {
    if (get_oneshot_locked_mods() & mask) return "lock";
    if (get_oneshot_mods() & mask) return "next";
    if (get_mods() & mask) return "held";
    return "";
}

bool display_task_user(void) {
    static const char *const names[] = {
        [BASE] = "BASE", [GAME] = "PLAY", [NAV] = "NAV", [NUM] = "NUM",
        [SYM] = "SYM", [FN] = "FN", [SYSTEM] = "SYSTEM",
    };
    static const char *const hints[][5] = {
        [BASE]   = {"F+J  Shift", "D+K  Esc", "X+C  Copy", "C+V  Paste", ",+.  ~/"},
        [GAME]   = {"Combos off", "NAV  Digits", "NAV+G  Esc", "Thumb  Alt", "FN+G  Exit"},
        [NAV]    = {"Tap for next", "G  Caps Word", "H J K L  Move", "Q-T  12345", "Z-B  67890"},
        [NUM]    = {"Q-T  12345", "Z-B  67890", "G  Escape", "A S D F  Play", "FN+G  Exit"},
        [SYM]    = {"F  = / Shift", "G  +", "H  -", "N  _", "L  Pipe"},
        [FN]     = {"G  Game", "D  FPS limit", "F  Preset", "A S  F11 F12", "Hold J  Sys"},
        [SYSTEM] = {"B  Boot", "L  RGB", "K  Effect", "W E R  +", "X C V  -"},
    };

    uint8_t layer = get_highest_layer(layer_state);
    draw_row(0, layer_state_is(GAME) ? "GAME" : "TYPE", NULL);
    draw_row(1, names[layer], NULL);

    // The USB half owns one-shot and Caps Word state. Only the layer state
    // needed for the shortcut legend is shared with the other half.
    if (is_keyboard_master()) {
        bool nav = layer == NAV;
        const char *gui = apple_host() ? (nav ? "D Cmd" : "Cmd") : (nav ? "D Super" : "Super");
        draw_row(2, nav ? "A Alt" : "Alt", modifier_state(MOD_MASK_ALT));
        draw_row(3, nav ? "S Ctrl" : "Ctrl", modifier_state(MOD_MASK_CTRL));
        draw_row(4, gui, modifier_state(MOD_MASK_GUI));
        draw_row(5, nav ? "F Shift" : "Shift", modifier_state(MOD_MASK_SHIFT));
        draw_row(6, "Caps Word", is_caps_word_on() ? "on" : "");
    } else {
        for (uint8_t i = 0; i < 5; i++) {
            draw_row(2 + i, hints[layer][i], NULL);
        }
    }
    return false;
}
