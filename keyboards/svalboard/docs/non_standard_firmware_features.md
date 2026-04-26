# Non-standard/Advanced Firmware Features

- [Non-standard/Advanced Firmware Features](#non-standardadvanced-firmware-features)
  - [Introduction](#introduction)
  - [Achordion](#achordion)
    - [Toggling Achordion](#toggling-achordion)
    - [Customizing Achordion](#customizing-achordion)
  - [Caps Word](#caps-word)
  - [Dual-Function (Mod-Tap) Keys With Modified/Advanced Tap Values](#dual-function-mod-tap-keys-with-modifiedadvanced-tap-values)
  - [23 + 45 = 67](#23--45--67)
  - [Output Status](#output-status)
  - [Unicode Language Packs](#unicode-language-packs)
    - [OS compatibility](#os-compatibility)
    - [Setting the input mode](#setting-the-input-mode)
    - [Using the accent keycodes in Vial](#using-the-accent-keycodes-in-vial)

## Introduction

The default Svalboard firmware supports a number of firmware features that are
not standard to Vial/QMK, the use/configuration of which is detailed here.

## Achordion

Many users find it helpful to use "mod-tap" keys, where a key acts as a normal
key when tapped but acts as a modifier (e.g. shift) when held. This is commonly
used for what are called "Home Row Mods" (HRMs), where the home row of the
keyboard also functions as modifier keys, freeing up other keys and allowing for
modifiers without finger movement. For instance, the left index finger (on
QWERTY) would function as `f` when tapped and `Shift` when held.

A common problem encountered with such dual-function keys, however, is
unintentional firing of mods with fast rolls, for instance `ds` on QWERTY
resolving as `Ctrl-s` instead. Achordion fixes this problem by defining what
pairs of keys can or cannot resolve to modifiers. By default, the Svalboard will
not consider mod-taps on the same half of the board, unless waiting out a
sufficiently long timer (1000 ms, by default). This allows for fast rolls of
dual-function keys on the same hand without misfire, but has the downside of
slowing down same-handed dual-function use when actually desired.

### Toggling Achordion

If this behavior is not desirable, Achordion can be toggled off/on by binding
the `Toggle ACH` key in the `User` tab of Vial somewhere in your layout and
pressing it.

![The "Toggle ACH" key in the "User" tab of Vial.](images/vial_toggle_achordion.png)

![The "Toggle ACH" key in the "Mouse and Special Keys" -> "Keyboard's custom
keys" tab of Keybard.](images/kb_toggle_achordion.png)

*The Svalboard remembers this setting, so you won't need to do it every time you
plug in your keyboard.*

**Note that such permanent toggles cannot be placed on the automouse layer, as
keys that permanently change the Svalboards state are forbidden there to avoid
burning out the EEPROM.**

### Customizing Achordion

If more complex Achordion behavior than same-hand inactivation is desired, it
can be customized further. This requires compiling custom firmware and should be
attempted only with some knowledge of QMK/C. See
[Achordion: Customizing the tap-hold
decision](https://getreuer.info/posts/keyboards/achordion/index.html#customization)
for more information.

## Caps Word

Caps Word is a modern alternative to Caps Lock, aimed at typing single words in
all-caps. When activated, Caps Word will capitalize letters until either a 5
second idle timer elapses, or any key but the following is pressed:

* `a`-`z`
* `0`-`9`
* `-`/`_`
* `Bksp`/`Del`

In practice, this means that you get one word of capitalization, which is
convenient for typing e.g. `QMK`.

It additionally automatically converts `-` to `_`, making it very easy to type
in `SCREAMING_SNAKE_CASE`.

Using Shift during Caps Word acts the same as during Caps Lock, allowing you to
type lowercase temporarily without inactivating Caps Word.

To use Caps Word, bind `Caps Word Toggle` in the `User` tab of Vial somewhere in
your layout.

![The "Caps Word Toggle" key in the "User" tab of Vial](images/vial_caps_word_key.png)

![The "Caps Word Toggle" key in the "Mouse and Special Keys" -> "Keyboard's custom
keys" tab of Keybard.](images/kb_caps_word_key.png)

## Dual-Function (Mod-Tap) Keys With Modified/Advanced Tap Values

A shortcoming of QMK is that dual-function keys (for instance, mod-taps) can
only have "basic" keycodes as their tapped value. For instance, one cannot have
`!` as the tapped value of a dual-function key, because QMK encodes it as
`Shift-1`.

The Svalboard firmware includes a custom workaround to allow for this behavior:
**If a dual-function key has its tap value set to transparent
(`KC_TRANSPARENT`), it will use the value of the next highest active layer
instead, even if that is a "complex" key.**

Thus, in the following layout, if Layers 4 and 5 are active, and the circled key
is held, it will resolve to shift, due to the mod-tap defined on layer 5, but if
it is tapped, it will resolve to `#`, as the tap value is transparent on layer
5, and the value on layer 4 is set to `Shift-3`.

![A screenshot of Vial, showing a circled key that is set to
`LSft_T(KC_TRANSPARENT)` on layer 5 and to `LSft(KC_3)` on layer
4.](images/dual_function_transparency.png)

If you have difficulty with this feature, remember that you need to have both
layers active! It will take the value of the next *active* layer, not the layer
immediately numerically beneath.

## 23 + 45 = 67

Activating a layer while a key is held is a common feature in many individuals'
layouts. For instance, one might hold a thumb key down to activate a number and
symbol layer.

The Svalboard firmware includes two custom keys to make this work even better.

The keys labeled `MO 23 45=67` and `MO 45 23=67` in the `User` tab of Vial have
the following behavior:

* When held, they **activate two layers**, not just one. `MO 23 45=67` will
  activate layer 2 and 3, while `MO 45 23=67` will activate layer 4 and 5.
* **When both are held, they activate layer 6 and 7**. Thus, this behavior is
  referred to as "23 + 45 = 67."

![The "MO 23 45=67" and "MO 45 23=67" keys in the "User" tab of
Vial](images/vial_23_45_67_keys.png)

![The "MO 23 45=67" and "MO 45 23=67" keys in the "Mouse and Special Keys" -> "Keyboard's custom
keys" tab of Keybard.](images/kb_23_45_67_keys.png)

The advantages of these keys are as follow:

* Activating two layers at once means it is easy to use modified mod-tap keys
  (see
  [Dual-Function (Mod-Tap) Keys With Modified/Advanced Tap
  Values](#dual-function-mod-tap-keys-with-modifiedadvanced-tap-values) for more
  information); if you will have HRMs on a layer with symbols, this is
  essential, as you can place your mod-taps on layer 3 and your modified values
  on layer 2, for example.
* Three layers can be reached with only two keys, with the third layer being
  reached by holding both (regardless of the order they are pressed in).

## Output Status

The `Output Status` key in the `User` tab of Vial is useful for debugging
purposes.

Binding it in your layout and pressing it will make the Svalboard type out information
about its current state:

```text
<firmware version of master>
Left Ptr: Scroll <yes/no>, cpi: <current DPI>, Right Ptr: Scroll <yes/no>, cpi: <current DPI>
Achordion: <yes/no>, MH Keys Timer: <current automouse timeout in ms, or -1 for infinite>
```

![The "Output Status" key in the "User" tab of Vial](images/vial_output_status_key.png)

![The "Output Status" key in the "Mouse and Special Keys" -> "Keyboard's custom
keys" tab of Keybard.](images/kb_output_status_key.png)

## Unicode Language Packs

The Svalboard Vial firmware can expose extra custom Vial keycodes that type
accented letters for a given language (e.g. `é`, `ñ`, `č`). Because every extra
keycode takes a slot in Vial's custom-keycode palette — and the total custom
keycode budget is small — accents are opt-in and compiled in per language.

By default, no accent keycodes are compiled and the Vial palette stays small.
To enable one or more languages, set the `UNICODE_LANGUAGES` variable when
building the `vial` keymap. The value is a space-separated list of language
names:

```bash
UNICODE_LANGUAGES="french" make svalboard/left:vial
UNICODE_LANGUAGES="french german spanish" make svalboard/right:vial
```

Supported language names come from the `languages` column of
`keyboards/svalboard/keymaps/vial/unicode/unicode_accents.tsv`. Passing an
unknown name will fail the build and print the full list of valid names.
Selecting too many languages at once will fail the build with
`Too many SV_* keycodes: <n> > 64`: pick the subset you actually use.

### OS compatibility

QMK types accents by sending the Unicode codepoint through an OS-specific input
method. The experience varies significantly by platform:

| OS | Input method | Quality | Setup required |
|---|---|---|---|
| macOS | Unicode Hex Input | Excellent — silent, works in all GUI apps | None — auto-detected at connection |
| Windows | [WinCompose](https://github.com/samhocevar/wincompose) | Excellent — silent, works in all GUI apps | Install WinCompose; tap `SV_UC_WINC` once |
| Linux | IBus (Ctrl+Shift+U) | Limited — composing sequence is visible while typing | IBus must be running; auto-detected at connection |

**Linux caveat.** The IBus input method types the Unicode codepoint as a visible
sequence of keystrokes that IBus then replaces with the final character. This is
an OS-level limitation with no silent alternative in QMK. For smooth accent
typing on Linux, configure a custom XKB layout at the OS level instead.

**Terminal caveat.** Accent keycodes do not work in terminals on any OS. The
OS input methods used (Unicode Hex Input, IBus, WinCompose) only function in
GUI apps.

### Setting the input mode

The firmware auto-detects macOS and Linux at connection time and sets the
correct input mode. On Windows, auto-detection is not available — tap
`SV_UC_WINC` once after connecting to activate WinCompose mode.

When compiled with a language pack, three mode-switching keycodes appear in the
**User** tab of Vial alongside the accent keycodes:

| Keycode | Sets mode for |
|---|---|
| `SV_UC_MAC` | macOS |
| `SV_UC_LINX` | Linux (IBus) |
| `SV_UC_WINC` | Windows (WinCompose) |

Tap one to override whatever the auto-detection set, or to switch modes when
using the same keyboard across multiple OSes.

### Using the accent keycodes in Vial

After flashing the firmware, open Vial and go to the **User** tab →
**Keyboard's custom keys**. The compiled accent keycodes appear there as `SV_*`
entries (e.g. `SV_E_ACUTE`). Bind them to keys on any layer exactly as you
would any other custom key.

The firmware build generates the C headers it needs without rewriting the
tracked Vial definition. To make Vial show named accent keys locally, run
`keyboards/svalboard/keymaps/vial/unicode/build_sval_unicode.py` with
`--out-json keyboards/svalboard/keymaps/vial/vial.json`; the resulting diff is
local — do not commit it upstream unless you are changing the default.
