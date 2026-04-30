/*
Copyright 2026 jeffzi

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

#include "sval_shifted_punctuation.h"

typedef struct {
    uint16_t keycode;
    uint16_t unshifted_keycode;
    uint16_t shifted_keycode;
} sval_shifted_punctuation_t;

static const sval_shifted_punctuation_t shifted_punctuation[] = {
    {SV_COMMA_SEMICOLON, KC_COMMA, KC_SEMICOLON},
    {SV_PERIOD_COLON, KC_DOT, KC_COLON},
    {SV_EXCLAMATION_QUESTION, KC_EXCLAIM, KC_QUESTION},
};

static uint16_t registered_keycode = KC_NO;

static const sval_shifted_punctuation_t *find_shifted_punctuation(uint16_t keycode) {
    for (uint8_t i = 0; i < sizeof(shifted_punctuation) / sizeof(shifted_punctuation[0]); ++i) {
        if (keycode == shifted_punctuation[i].keycode) {
            return &shifted_punctuation[i];
        }
    }

    return NULL;
}

static uint8_t active_shift_mods(void) {
    uint8_t mods = get_mods() | get_weak_mods();
#ifndef NO_ACTION_ONESHOT
    mods |= get_oneshot_mods();
#endif
    return mods & MOD_MASK_SHIFT;
}

static void register_punctuation_keycode(uint16_t keycode, bool shift_is_active) {
    if (!shift_is_active) {
        register_code16(keycode);
        return;
    }

    // If the target already carries shift (e.g. KC_COLON, KC_QUESTION), register
    // it directly. Stripping and restoring shift would emit a spurious empty HID
    // report between the modifier-off and modifier-on states. The keycode's own
    // shift bit combines with the user's held shift to produce the right character.
    if (IS_QK_MODS(keycode) && (QK_MODS_GET_MODS(keycode) & MOD_LSFT) != 0) {
        register_code16(keycode);
        return;
    }

    // Plain keycode that must arrive without shift (e.g. KC_SEMICOLON for `;`
    // while the user holds shift). Strip shift, register, then restore mods.
    const uint8_t mods = get_mods();
    del_weak_mods(MOD_MASK_SHIFT);
#ifndef NO_ACTION_ONESHOT
    del_oneshot_mods(MOD_MASK_SHIFT);
#endif
    unregister_mods(MOD_MASK_SHIFT);
    register_code16(keycode);
    set_mods(mods);
}

bool process_sval_shifted_punctuation(uint16_t keycode, keyrecord_t *record) {
    if (registered_keycode != KC_NO) {
        unregister_code16(registered_keycode);
        registered_keycode = KC_NO;
    }

    const sval_shifted_punctuation_t *punctuation = find_shifted_punctuation(keycode);
    if (punctuation == NULL) {
        return true;
    }

    if (!record->event.pressed) {
        return false;
    }

    const bool shift_is_active = active_shift_mods() != 0;
    registered_keycode = shift_is_active ? punctuation->shifted_keycode : punctuation->unshifted_keycode;
    register_punctuation_keycode(registered_keycode, shift_is_active);

    return false;
}
