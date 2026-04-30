/*
Copyright 2023 Morgan Venable @_claussen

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
#pragma once

#include QMK_KEYBOARD_H
#include <stdbool.h>
#include <stdint.h>
#include "svalboard.h"

enum my_keycodes {
    SV_LEFT_DPI_INC = QK_KB_0,
    SV_LEFT_DPI_DEC,
    SV_RIGHT_DPI_INC,
    SV_RIGHT_DPI_DEC,
    SV_LEFT_SCROLL_TOGGLE,
    SV_RIGHT_SCROLL_TOGGLE,
    SV_RECALIBRATE_POINTER,
    SV_MH_CHANGE_TIMEOUTS,
    SV_CAPS_WORD,
    SV_AXIS_SCROLL_LOCK,
    SV_TOGGLE_23_67,
    SV_TOGGLE_45_67,
    SV_SNIPER_2,
    SV_SNIPER_3,
    SV_SNIPER_5,
    SV_SCROLL_HOLD,
    SV_SCROLL_TOGGLE,
    SV_OUTPUT_STATUS,
    SV_TOGGLE_AUTOMOUSE,
    SV_TURBO_SCAN,
#ifdef SVALBOARD_UNICODE_ENABLE
    SV_UC_LINX,
    SV_UC_MAC,
    SV_UC_WINC,
    SV_UNICODE_MODE_LAST = SV_UC_WINC,
#endif
};

#ifdef SVALBOARD_UNICODE_ENABLE
// Accent keycodes are Vial-keymap-only and generated from UNICODE_LANGUAGES.
#    include "sval_unicode_keycodes.h"
#endif

enum svalboard_user_keycodes {
    KC_NORMAL_HOLD = SAFE_RANGE,
    KC_FUNC_HOLD,
    SV_SAFE_RANGE, // Keycodes over this are safe on Svalboard.
};

_Static_assert((uint16_t)SV_LEFT_DPI_INC == (uint16_t)QK_KB_0, "Vial custom keycodes must start in the keyboard keycode range.");
#ifdef SVAL_UNICODE_HAS_ACCENTS
_Static_assert((uint16_t)SV_UNICODE_ACCENT_LAST <= (uint16_t)QK_KB_MAX, "Vial custom keycodes must stay within the keyboard keycode range.");
#elif defined(SVALBOARD_UNICODE_ENABLE)
_Static_assert((uint16_t)SV_UNICODE_MODE_LAST <= (uint16_t)QK_KB_MAX, "Vial custom keycodes must stay within the keyboard keycode range.");
#else
_Static_assert((uint16_t)SV_TURBO_SCAN <= (uint16_t)QK_KB_MAX, "Vial custom keycodes must stay within the keyboard keycode range.");
#endif
_Static_assert((uint16_t)KC_NORMAL_HOLD == (uint16_t)SAFE_RANGE, "Non-Vial custom keycodes must remain in the user keycode range.");

#define MH_AUTO_BUTTONS_LAYER (DYNAMIC_KEYMAP_LAYER_COUNT - 1)
