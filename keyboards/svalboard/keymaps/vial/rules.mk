VIA_ENABLE = yes
VIAL_ENABLE = yes
VIAL_INSECURE ?= yes

STENO_ENABLE = yes
STENO_PROTOCOL = geminipr

SRC += ../sval_shifted_punctuation.c

# Unicode accent language packs.
# Space-separated list of languages whose accented letters should ship as
# custom Vial keycodes. Empty = no accent keycodes compiled in (smallest
# firmware, cleanest Vial palette). See unicode/unicode_accents.tsv for the
# full list of supported languages.
UNICODE_LANGUAGES ?=

ifneq ($(strip $(UNICODE_LANGUAGES)),)
UNICODEMAP_ENABLE = yes
SRC += sval_unicode.c
OPT_DEFS += -DSVALBOARD_UNICODE_ENABLE

# KEYMAP_PATH isn't set yet when the keymap-level rules.mk is parsed, so
# derive the keymap dir from this file's own location via MAKEFILE_LIST.
SVAL_KEYMAP_DIR          := $(patsubst %/,%,$(dir $(lastword $(MAKEFILE_LIST))))
SVAL_UNICODE_DIR         := $(SVAL_KEYMAP_DIR)/unicode
SVAL_UNICODE_OUT_DIR     := $(SVAL_KEYMAP_DIR)/generated
SVAL_UNICODE_BUILDER     := $(SVAL_UNICODE_DIR)/build_sval_unicode.py
SVAL_UNICODE_TSV         := $(SVAL_UNICODE_DIR)/unicode_accents.tsv
SVAL_UNICODE_BASE_JSON   := $(SVAL_KEYMAP_DIR)/vial.json
SVAL_UNICODE_KEYCODES_H  := $(SVAL_UNICODE_OUT_DIR)/sval_unicode_keycodes.h
SVAL_UNICODE_GENERATED_H := $(SVAL_UNICODE_OUT_DIR)/sval_unicode_generated.h
SVAL_UNICODE_GENERATED_C := $(SVAL_UNICODE_OUT_DIR)/sval_unicode_generated.c

# Run the codegen at parse time so the generated headers exist before any
# compilation rule fires. write_if_changed inside the script keeps this
# no-op for incremental builds. Errors from the script are captured and
# surfaced via $(error).
SVAL_UNICODE_VIAL_JSON   := $(SVAL_UNICODE_OUT_DIR)/vial.json

SVAL_UNICODE_CODEGEN_LOG := $(shell python3 $(SVAL_UNICODE_BUILDER) \
    --tsv $(SVAL_UNICODE_TSV) \
    --base $(SVAL_UNICODE_BASE_JSON) \
    --languages "$(UNICODE_LANGUAGES)" \
    --out-keycodes-h $(SVAL_UNICODE_KEYCODES_H) \
    --out-h $(SVAL_UNICODE_GENERATED_H) \
    --out-c $(SVAL_UNICODE_GENERATED_C) \
    --out-json $(SVAL_UNICODE_VIAL_JSON) 2>&1 && echo __SVAL_UNICODE_OK__)

ifeq (,$(findstring __SVAL_UNICODE_OK__,$(SVAL_UNICODE_CODEGEN_LOG)))
$(error Svalboard unicode codegen failed: $(SVAL_UNICODE_CODEGEN_LOG))
endif

VIAL_JSON := $(SVAL_UNICODE_VIAL_JSON)
EXTRAINCDIRS += $(SVAL_UNICODE_OUT_DIR)
endif
