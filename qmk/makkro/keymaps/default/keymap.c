// makkro — default keymap
// 3×3 macro pad + 3 rotary encoders (with click switches)
//
// Physical layout:
//   ┌───────┬───────┬───────┐
//   │  K00  │  K01  │  K02  │  ← Row 0  (regular keys)
//   ├───────┼───────┼───────┤
//   │  K10  │  K11  │  K12  │  ← Row 1  (regular keys)
//   ├───────┼───────┼───────┤
//   │  K20  │  K21  │  K22  │  ← Row 2  (regular keys)
//   ├───────┼───────┼───────┤
//   │ ENC1  │ ENC2  │ ENC3  │  ← Row 3  (encoder click switches)
//   └───────┴───────┴───────┘
//      ↑       ↑       ↑
//   Encoder 1  2      3  (rotary)
//
// BASE layer encoders:
//   ENC1  CCW=Vol Down   / CW=Vol Up
//   ENC2  CCW=Prev Track / CW=Next Track
//   ENC3  CCW=Scroll Down / CW=Scroll Up
//
// FN layer encoders (hold ENC3 switch):
//   ENC1  CCW=RGB Hue-   / CW=RGB Hue+
//   ENC2  CCW=RGB Sat-   / CW=RGB Sat+
//   ENC3  CCW=RGB Bri-   / CW=RGB Bri+

#include QMK_KEYBOARD_H

// ── Layers ───────────────────────────────────────────────────────────────────
enum layers {
    BASE = 0,
    FN,
};

// ── Keymaps ──────────────────────────────────────────────────────────────────
// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    /*
     * BASE
     * ┌────────┬────────┬────────┐
     * │  1     │  2     │  3     │
     * ├────────┼────────┼────────┤
     * │  4     │  5     │  6     │
     * ├────────┼────────┼────────┤
     * │  7     │  8     │  9     │
     * ├────────┼────────┼────────┤
     * │ MUTE   │ PLAY   │ MO(FN) │
     * └────────┴────────┴────────┘
     */
    [BASE] = LAYOUT(
        KC_1,    KC_2,    KC_3,
        KC_4,    KC_5,    KC_6,
        KC_7,    KC_8,    KC_9,
        KC_MUTE, KC_MPLY, MO(FN)
    ),

    /*
     * FN  (hold ENC3 switch)
     * ┌────────┬────────┬────────┐
     * │  F1    │  F2    │  F3    │
     * ├────────┼────────┼────────┤
     * │  F4    │  F5    │  F6    │
     * ├────────┼────────┼────────┤
     * │  F7    │  F8    │  F9    │
     * ├────────┼────────┼────────┤
     * │ RESET  │RGB_TOG │ ─────  │
     * └────────┴────────┴────────┘
     */
    [FN] = LAYOUT(
        KC_F1,   KC_F2,   KC_F3,
        KC_F4,   KC_F5,   KC_F6,
        KC_F7,   KC_F8,   KC_F9,
        QK_BOOT, RGB_TOG, _______
    ),
};
// clang-format on

// ── Encoder callbacks ────────────────────────────────────────────────────────
bool encoder_update_user(uint8_t index, bool clockwise) {
    switch (index) {
        case 0: // ENC1 — volume / RGB hue
            if (IS_LAYER_ON(FN)) {
                tap_code(clockwise ? RGB_HUI : RGB_HUD);
            } else {
                tap_code(clockwise ? KC_VOLU : KC_VOLD);
            }
            break;

        case 1: // ENC2 — track / RGB saturation
            if (IS_LAYER_ON(FN)) {
                tap_code(clockwise ? RGB_SAI : RGB_SAD);
            } else {
                tap_code(clockwise ? KC_MNXT : KC_MPRV);
            }
            break;

        case 2: // ENC3 — scroll / RGB brightness
            if (IS_LAYER_ON(FN)) {
                tap_code(clockwise ? RGB_VAI : RGB_VAD);
            } else {
                tap_code(clockwise ? KC_WH_U : KC_WH_D);
            }
            break;
    }
    return false; // return true to allow further processing
}
