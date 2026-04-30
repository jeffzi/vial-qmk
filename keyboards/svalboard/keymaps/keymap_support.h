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
#include "sval_shifted_punctuation.h"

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
