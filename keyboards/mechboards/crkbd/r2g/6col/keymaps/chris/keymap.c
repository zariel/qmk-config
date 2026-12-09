#include QMK_KEYBOARD_H
#include "keymap_uk.h"

enum layers {
    BASE,
    NAV,
    SYM,
    FN,
};

enum custom_keycodes {
    CLIP_COPY = SAFE_RANGE,
    CLIP_PASTE,
    HOME_PATH,
};

const uint16_t PROGMEM copy_combo[]  = {KC_X, KC_C, COMBO_END};
const uint16_t PROGMEM paste_combo[] = {KC_C, KC_V, COMBO_END};
const uint16_t PROGMEM shift_combo[] = {KC_F, KC_J, COMBO_END};
const uint16_t PROGMEM ctrl_combo[]  = {KC_J, KC_K, COMBO_END};
const uint16_t PROGMEM tab_combo[]   = {KC_S, KC_D, COMBO_END};
const uint16_t PROGMEM home_combo[]  = {KC_COMM, KC_DOT, COMBO_END};

combo_t key_combos[] = {
    COMBO(copy_combo, CLIP_COPY),
    COMBO(paste_combo, CLIP_PASTE),
    COMBO(shift_combo, OSM(MOD_LSFT)),
    COMBO(ctrl_combo, OSM(MOD_LCTL)),
    COMBO(tab_combo, KC_TAB),
    COMBO(home_combo, HOME_PATH),
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYOUT_split_3x6_3(
        KC_TAB,        KC_Q, KC_W, KC_E,          KC_R,    KC_T,        KC_Y,   KC_U,    KC_I,    KC_O,   KC_P,    UK_PIPE,
        OSM(MOD_LCTL), KC_A, KC_S, KC_D,          KC_F,    KC_G,        KC_H,   KC_J,    KC_K,    KC_L,   KC_SCLN, KC_QUOT,
        OSM(MOD_LSFT), KC_Z, KC_X, KC_C,          KC_V,    KC_B,        KC_N,   KC_M,    KC_COMM, KC_DOT, KC_SLSH, KC_ESC,
                                   OSM(MOD_LGUI), MO(NAV), KC_SPC,      KC_ENT, MO(SYM), KC_BSPC
    ),
    [NAV] = LAYOUT_split_3x6_3(
        KC_TRNS, KC_NO,         KC_NO,         KC_NO,         KC_NO,         KC_NO,          UK_CIRC, UK_LCBR, UK_RCBR, UK_PERC, KC_NO,   KC_BSPC,
        KC_TRNS, OSM(MOD_LCTL), OSM(MOD_LALT), OSM(MOD_LGUI), OSM(MOD_LSFT), CW_TOGG,        KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_GRV,  KC_NO,
        KC_TRNS, KC_NO,         KC_NO,         KC_NO,         KC_NO,         KC_NO,          KC_HOME, KC_PGDN, KC_PGUP, KC_END,  UK_QUES, KC_DEL,
                                               KC_TRNS,       KC_NO,         KC_TRNS,        KC_TRNS, KC_TRNS, KC_TRNS
    ),
    [SYM] = LAYOUT_split_3x6_3(
        UK_GRV,  KC_1,          KC_2,         KC_3,          KC_4,           KC_5,            KC_6,          KC_7,       KC_8,    KC_9,    KC_0,    UK_HASH,
        KC_TRNS, LSFT(KC_COMM), LSFT(KC_DOT), LSFT(KC_SCLN), LSFT_T(KC_EQL), UK_PLUS,         KC_MINS,       LSFT(KC_9), KC_LBRC, UK_PIPE, KC_COMM, UK_DQUO,
        KC_TRNS, LSFT(KC_7),    LSFT(KC_4),   LSFT(KC_1),    LSFT(KC_8),     UK_AT,           LSFT(KC_MINS), LSFT(KC_0), KC_RBRC, KC_DOT,  KC_SLSH, UK_BSLS,
                                              KC_TRNS,       KC_TRNS,        KC_TRNS,         KC_TRNS,       KC_NO,      KC_TRNS
    ),
    [FN] = LAYOUT_split_3x6_3(
        RM_TOGG, KC_F1,   KC_F2,   KC_F3,         KC_F4,   KC_F5,        KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,    KC_NO,
        RM_NEXT, KC_F11,  KC_F12,  RM_HUEU,       RM_SATU, RM_VALU,      KC_MPRV, KC_VOLD, KC_MPLY, KC_VOLU, KC_MNXT,   KC_NO,
        QK_BOOT, RM_HUED, RM_SATD, RM_VALD,       KC_NO,   KC_NO,        KC_MUTE, KC_BRID, KC_BRIU, KC_PSCR, LSG(KC_4), QK_RBT,
                                   OSM(MOD_LGUI), KC_TRNS, KC_SPC,       KC_ENT,  KC_TRNS, KC_BSPC
    ),
};

layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, NAV, SYM, FN);
}


bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // UK_TILD rather than SEND_STRING, whose default table assumes a US layout.
    if (keycode == HOME_PATH) {
        if (record->event.pressed) {
            tap_code16(UK_TILD);
            tap_code16(UK_SLSH);
        }
        return false;
    }

    // Apple hosts use Cmd+C/V. Elsewhere send the Copy and Paste keys, which
    // the host maps to each application's own shortcut.
    if (keycode != CLIP_COPY && keycode != CLIP_PASTE) {
        return true;
    }
    if (record->event.pressed) {
        os_variant_t os    = detected_host_os();
        bool         apple = os == OS_MACOS || os == OS_IOS;
        if (keycode == CLIP_COPY) {
            tap_code16(apple ? LGUI(KC_C) : KC_COPY);
        } else {
            tap_code16(apple ? LGUI(KC_V) : KC_PASTE);
        }
    }
    return false;
}
