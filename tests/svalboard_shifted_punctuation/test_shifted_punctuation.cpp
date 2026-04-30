#include "test_common.hpp"

extern "C" {
#include "sval_shifted_punctuation.h"

bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    return process_sval_shifted_punctuation(keycode, record);
}
}

using testing::InSequence;

class SvalboardShiftedPunctuation : public TestFixture {};

struct shifted_punctuation_case_t {
    uint16_t custom_keycode;
    uint8_t  unshifted_report;
    bool     unshifted_report_uses_shift;
    uint8_t  shifted_report;
    bool     shifted_report_uses_shift;
    // True when the shifted keycode is a plain key that must be sent without
    // shift (e.g. KC_SEMICOLON for `;`). The implementation strips and restores
    // shift in that case, producing an empty report before the key report.
    // False when the shifted keycode already carries shift (e.g. KC_COLON,
    // KC_QUESTION): no strip/restore, so no empty report.
    bool     shifted_press_clears_mods;
};

class SvalboardShiftedPunctuationCases
    : public SvalboardShiftedPunctuation,
      public testing::WithParamInterface<shifted_punctuation_case_t> {};

static void expect_keycode_press(TestDriver& driver, uint8_t keycode, bool uses_shift) {
    if (uses_shift) {
        EXPECT_REPORT(driver, (KC_LEFT_SHIFT));
        EXPECT_REPORT(driver, (KC_LEFT_SHIFT, keycode));
    } else {
        EXPECT_REPORT(driver, (keycode));
    }
}

static void expect_keycode_release(TestDriver& driver, bool uses_shift, bool physical_shift_held) {
    if (uses_shift || physical_shift_held) {
        EXPECT_REPORT(driver, (KC_LEFT_SHIFT));
    }

    if (!physical_shift_held) {
        EXPECT_EMPTY_REPORT(driver);
    }
}

TEST_P(SvalboardShiftedPunctuationCases, SendsConfiguredUnshiftedAndShiftedPunctuation) {
    TestDriver driver;
    InSequence sequence;
    const shifted_punctuation_case_t punctuation_case = GetParam();
    auto key_shift       = KeymapKey(0, 0, 0, KC_LEFT_SHIFT);
    auto key_punctuation = KeymapKey(0, 1, 0, punctuation_case.custom_keycode);

    set_keymap({key_shift, key_punctuation});

    key_punctuation.press();
    expect_keycode_press(driver, punctuation_case.unshifted_report, punctuation_case.unshifted_report_uses_shift);
    run_one_scan_loop();

    key_punctuation.release();
    expect_keycode_release(driver, punctuation_case.unshifted_report_uses_shift, false);
    run_one_scan_loop();

    key_shift.press();
    EXPECT_REPORT(driver, (KC_LEFT_SHIFT));
    run_one_scan_loop();

    key_punctuation.press();
    if (punctuation_case.shifted_press_clears_mods) {
        EXPECT_EMPTY_REPORT(driver);
    }
    expect_keycode_press(driver, punctuation_case.shifted_report, punctuation_case.shifted_report_uses_shift);
    run_one_scan_loop();

    key_punctuation.release();
    expect_keycode_release(driver, punctuation_case.shifted_report_uses_shift, true);
    run_one_scan_loop();

    key_shift.release();
    EXPECT_EMPTY_REPORT(driver);
    run_one_scan_loop();
}

INSTANTIATE_TEST_SUITE_P(
    SvalboardShiftedPunctuationPairs,
    SvalboardShiftedPunctuationCases,
    testing::Values(
        shifted_punctuation_case_t{SV_COMMA_SEMICOLON,      KC_COMMA, false, KC_SEMICOLON, false, true },
        shifted_punctuation_case_t{SV_PERIOD_COLON,         KC_DOT,   false, KC_SEMICOLON, true,  false},
        shifted_punctuation_case_t{SV_EXCLAMATION_QUESTION, KC_1,     true,  KC_SLASH,     true,  false}
    )
);
