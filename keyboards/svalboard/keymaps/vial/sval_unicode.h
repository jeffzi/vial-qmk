// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "quantum/os_detection.h"

enum sval_unicode_binding_kind {
    SVAL_UNICODE_BINDING_NONE = 0,
    SVAL_UNICODE_BINDING_PAIR,
};

// sval_unicode_index and sval_unicode_id are synthesised from
// unicode/unicode_accents.tsv according to UNICODE_LANGUAGES.
#include "sval_unicode_generated.h"

typedef struct {
    uint8_t kind;
    uint8_t lower_index;
    uint8_t upper_index;
} sval_unicode_binding_t;

#ifdef SVAL_UNICODE_HAS_ACCENTS
sval_unicode_binding_t sval_unicode_binding(uint8_t id);
uint8_t sval_unicode_pair_index(sval_unicode_binding_t binding, bool shift_active, bool caps_lock_active);
#endif

bool sval_unicode_input_mode_for_os(os_variant_t os, uint8_t *input_mode);
