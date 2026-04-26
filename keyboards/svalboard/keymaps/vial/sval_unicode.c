// SPDX-License-Identifier: GPL-2.0-or-later

#include "progmem.h"
#include "sval_unicode.h"
#include "unicode.h"

// unicode_map[], unicode_pairs[], and sval_unicode_binding() are synthesised
// from unicode/unicode_accents.tsv according to UNICODE_LANGUAGES.
#include "sval_unicode_generated.c"

#ifdef SVAL_UNICODE_HAS_ACCENTS
uint8_t sval_unicode_pair_index(sval_unicode_binding_t binding, bool shift_active, bool caps_lock_active) {
    if (binding.kind != SVAL_UNICODE_BINDING_PAIR) {
        return 0;
    }

    return (shift_active ^ caps_lock_active) ? binding.upper_index : binding.lower_index;
}
#endif

bool sval_unicode_input_mode_for_os(os_variant_t os, uint8_t *input_mode) {
    if (input_mode == NULL) {
        return false;
    }

    switch (os) {
        case OS_MACOS:
        case OS_IOS:
            *input_mode = UNICODE_MODE_MACOS;
            return true;
        case OS_LINUX:
            *input_mode = UNICODE_MODE_LINUX;
            return true;
        default:
            return false;
    }
}
