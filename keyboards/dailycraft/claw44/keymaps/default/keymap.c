/*
Copyright 2012 Jun Wako <wakojun@gmail.com>
Copyright 2015 Jack Humbert
This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.
This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.
You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H

// Each layer gets a name for readability, which is then used in the keymap matrix below.
// The underscores don't mean anything - you can have a layer called STUFF or any other name.
// Layer names don't all need to be of the same length, obviously, and you can also skip them
// entirely and just use numbers.

enum layer_number {
    _QWERTY = 0,
    _RAISE,
    _LOWER,
    _GAME,
    _NUM,
};

enum custom_keycodes {
    KC_LNG_TH = SAFE_RANGE,  // tap: LNG2(英語), hold: LNG1(日本語)
    KC_COLN_SCLN,             // normal: :, shift: ;
};

static uint16_t lng_timer;
static bool     lng_hold_triggered;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case KC_COLN_SCLN: {
            if (record->event.pressed) {
                uint8_t mods = get_mods();
                if (mods & MOD_MASK_SHIFT) {
                    del_mods(MOD_MASK_SHIFT);
                    tap_code(KC_SCLN);
                    set_mods(mods);
                } else {
                    tap_code16(KC_COLN);
                }
            }
            return false;
        }
        case KC_LNG_TH:
            if (record->event.pressed) {
                lng_timer         = timer_read();
                lng_hold_triggered = false;
            } else {
                if (!lng_hold_triggered) {
                    tap_code(KC_LNG2);
                    lng_timer = 0;
                }
            }
            return false;
    }
    return true;
}

void matrix_scan_user(void) {
    if (lng_timer && timer_elapsed(lng_timer) > TAPPING_TERM) {
        if (!lng_hold_triggered) {
            lng_hold_triggered = true;
            tap_code(KC_LNG1);
            lng_timer = 0;
        }
    }
}

#define KC_L_SPC LT(_LOWER, KC_SPC)  // lower
#define KC_L_ESC LT(_LOWER, KC_ESC)  // lower or esc
#define KC_R_ENT LT(_RAISE, KC_ENT)  // raise
#define KC_G_JA LGUI_T(KC_LNG1)      // cmd or win
#define KC_G_EN LGUI_T(KC_LNG2)      // cmd or win
#define KC_C_BS  LCTL_T(KC_BSPC)     // ctrl or bs
#define KC_C_SPC LCTL_T(KC_SPC)      // ctrl or space
#define KC_A_DEL ALT_T(KC_DEL)       // alt
#define KC_A_ESC ALT_T(KC_ESC)       // alt or esc
#define KC_S_BS  LSFT_T(KC_BSPC)    // shift or bs
#define KC_G_DEL LGUI_T(KC_DEL)     // super or del
#define KC_S_SPC LSFT_T(KC_SPC)     // shift or space
#define KC_G_BS  LGUI_T(KC_BSPC)    // super or bs

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_QWERTY] = LAYOUT(
    //,--------+--------+---------+--------+---------+--------.   ,--------+---------+--------+---------+--------+--------.
       KC_ESC , KC_Q   , KC_W    , KC_E   , KC_R    , KC_T   ,     KC_Y   , KC_U    , KC_I   , KC_O    , KC_P   , KC_MINS,
    //|--------+--------+---------+--------+---------+--------|   |--------+---------+--------+---------+--------+--------|
       KC_TAB , KC_A   , KC_S    , KC_D   , KC_F    , KC_G   ,     KC_H   , KC_J    , KC_K   , KC_L    , KC_COLN_SCLN, KC_QUOT,
    //|--------+--------+---------+--------+---------+--------|   |--------+---------+--------+---------+--------+--------|
       MO(_NUM), KC_Z   , KC_X    , KC_C   , KC_V    , KC_B   ,     KC_N   , KC_M    , KC_COMM, KC_DOT  , KC_SLSH, KC_RSFT,
    //`--------+--------+---------+--------+---------+--------/   \--------+---------+--------+---------+--------+--------'
                         KC_LALT, KC_C_SPC, KC_L_ESC, KC_LNG_TH,    KC_BSPC, KC_R_ENT, KC_S_SPC, KC_G_DEL
    //                 `----------+--------+---------+--------'   `--------+---------+--------+---------'
    ),

    [_RAISE] = LAYOUT(
    //,--------+--------+--------+--------+--------+--------.   ,--------+--------+--------+--------+--------+--------.
       _______, KC_BSLS, KC_CIRC, KC_EXLM, KC_AMPR, KC_PIPE,     KC_AT  , KC_EQL , KC_PLUS, KC_ASTR, KC_PERC, KC_MINS,
    //|--------+--------+--------+--------+--------+--------|   |--------+--------+--------+--------+--------+--------|
       KC_LPRN, KC_HASH, KC_DLR , KC_DQT , KC_QUOT, KC_TILD,     KC_LEFT, KC_DOWN,  KC_UP , KC_RGHT, KC_GRV , KC_RPRN,
    //|--------+--------+--------+--------+--------+--------|   |--------+--------+--------+--------+--------+--------|
       _______, _______, _______, KC_LPRN, KC_LCBR, KC_LBRC,     KC_RBRC, KC_RCBR, KC_RPRN , _______, _______, _______,
    //`--------+--------+--------+--------+--------+--------/   \--------+--------+--------+--------+--------+--------'
                         _______, _______, _______, _______,     _______, _______, _______, QK_BOOT
    //                  `--------+--------+--------+--------'   `--------+--------+--------+--------'
    ),

    [_LOWER] = LAYOUT(
    //,--------+--------+--------+--------+--------+--------.   ,--------+--------+--------+--------+--------+--------.
       KC_F1  , KC_F2  , KC_F3  , KC_F4  , KC_F5  , KC_F6  ,     _______, KC_EQL , KC_PLUS, KC_ASTR, KC_PERC, KC_MINS,
    //|--------+--------+--------+--------+--------+--------|   |--------+--------+--------+--------+--------+--------|
       _______, KC_1   , KC_2   , KC_3   , KC_4   , KC_5   ,     KC_6   , KC_7   , KC_8   , KC_9   , KC_0   , _______,
    //|--------+--------+--------+--------+--------+--------|   |--------+--------+--------+--------+--------+--------|
       KC_F7  , KC_F8  , KC_F9  , KC_F10 , KC_F11 , KC_F12 ,     _______, _______, KC_COMM, KC_DOT , KC_SLSH, _______,
    //`--------+--------+--------+--------+--------+--------/   \--------+--------+--------+--------+--------+--------'
                         QK_BOOT  , _______, _______, _______,     _______, S(KC_ENT), KC_BSPC, TG(_GAME)
    //                  `--------+--------+--------+--------'   `--------+--------+--------+--------'
    ),

    [_NUM] = LAYOUT(
    //,--------+--------+--------+--------+--------+--------.   ,--------+--------+--------+--------+--------+--------.
       _______, _______, _______, _______, _______, _______,     KC_PLUS, KC_7   , KC_8   , KC_9   , _______, _______,
    //|--------+--------+--------+--------+--------+--------|   |--------+--------+--------+--------+--------+--------|
       _______, _______, _______, _______, _______, _______,     KC_MINS, KC_4   , KC_5   , KC_6   , _______, _______,
    //|--------+--------+--------+--------+--------+--------|   |--------+--------+--------+--------+--------+--------|
       _______, _______, _______, _______, _______, _______,     ________, KC_1   , KC_2   , KC_3   , _______, _______,
    //`--------+--------+--------+--------+--------+--------/   \--------+--------+--------+--------+--------+--------'
                         _______, _______, _______, _______,     _______, _______, _______, KC_0
    //                  `--------+--------+--------+--------'   `--------+--------+--------+--------'
    ),

    [_GAME] = LAYOUT(
    //,--------+--------+--------+--------+--------+--------.   ,--------+--------+--------+--------+--------+--------.
       _______, _______, _______, KC_D   , KC_D   , _______,     _______, KC_K   , KC_K   , _______, _______, _______,
    //|--------+--------+--------+--------+--------+--------|   |--------+--------+--------+--------+--------+--------|
       _______, _______, _______, KC_F   , KC_F   , _______,     _______, KC_J   , KC_J   , _______, _______, _______,
    //|--------+--------+--------+--------+--------+--------|   |--------+--------+--------+--------+--------+--------|
       _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, _______,
    //`--------+--------+--------+--------+--------+--------/   \--------+--------+--------+--------+--------+--------'
                         _______, _______, _______, _______,     _______, _______, _______, TG(_GAME)
    //                  `--------+--------+--------+--------'   `--------+--------+--------+--------'
    ),
};
