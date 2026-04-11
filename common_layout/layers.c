const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

// BASE_MAC / BASE_WIN / BASE_LIN
// ┌────────┬────────┬────────┬────────┬────────┐   ┌────────┬────────┬────────┬────────┬────────┐
// │   Q    │   W    │   E    │   R    │   T    │   │   Y    │   U    │   I    │   O    │   P    │
// ├────────┼────────┼────────┼────────┼────────┤   ├────────┼────────┼────────┼────────┼────────┤
// │ CTL/A  │ ALT/S  │ GUI/D  │ ARR/F  │   G    │   │   H    │ SCMDJ  │ GUI/K  │ ALT/L  │ CTL/;  │
// ├────────┼────────┼────────┼────────┼────────┤   ├────────┼────────┼────────┼────────┼────────┤
// │ SFT/Z  │ FUN/X  │   C    │ SFT/V  │   B    │   │   N    │ SFT/M  │   ,    │ FUN/.  │ SFT//  │
// └────────┴────────┴────────┴────────┴────────┘   └────────┴────────┴────────┴────────┴────────┘
//                   ┌────────┬────────┬────────┐   ┌────────┬────────┬────────┐
//                   │  ____  │GUI/BSP │SYM/TAB │   │SFT/SPC │LEADER  │  ____  │
//                   └────────┴────────┴────────┘   └────────┴────────┴────────┘
[BASE_MAC] = LAYOUT_minimalist(
    KC_Q,   KC_W,   KC_E,   KC_R,     KC_T,       KC_Y,   KC_U,      KC_I,     KC_O,    KC_P,
    C_A,    ALT_S,  LOWD,   ARRF,     KC_G,       KC_H,   SCMDJ_MAC, LOWK,     ALT_L,   C_SCLN,
    LSFT_Z, FUNCX,  KC_C,   SV,       KC_B,       KC_N,   SM,        KC_COMM,  FUNCDOT, LSFT_SLSH,
                    KC_NO,  CMDBACK,  LOWTAB,     SSPACE, CMDALTS,   KC_NO
),
[BASE_WIN] = LAYOUT_minimalist(
    KC_Q,   KC_W,   KC_E,   KC_R,     KC_T,       KC_Y,   KC_U,      KC_I,     KC_O,    KC_P,
    C_A,    ALT_S,  LOWD,   ARRF,     KC_G,       KC_H,   SCMDJ_WIN, LOWK,     ALT_L,   C_SCLN,
    LSFT_Z, FUNCX,  KC_C,   SV,       KC_B,       KC_N,   SM,        KC_COMM,  FUNCDOT, LSFT_SLSH,
                    KC_NO,  CMDBACK,  LOWTAB,     SSPACE, CMDALTS,   KC_NO
),
[BASE_LIN] = LAYOUT_minimalist(
    KC_Q,   KC_W,   KC_E,   KC_R,     KC_T,       KC_Y,   KC_U,      KC_I,     KC_O,    KC_P,
    C_A,    ALT_S,  LOWD,   ARRF,     KC_G,       KC_H,   SCMDJ_WIN, LOWK,     ALT_L,   C_SCLN,
    LSFT_Z, FUNCX,  KC_C,   SV,       KC_B,       KC_N,   SM,        KC_COMM,  FUNCDOT, LSFT_SLSH,
                    KC_NO,  CMDBACK,  LOWTAB,     SSPACE, CMDALTS,   KC_NO
),

// SYMB
// ┌────────┬────────┬────────┬────────┬────────┐   ┌────────┬────────┬────────┬────────┬────────┐
// │   !    │   +    │  -/_   │   =    │  (/<   │   │  )/>   │   7    │   8    │   9    │   &    │
// ├────────┼────────┼────────┼────────┼────────┤   ├────────┼────────┼────────┼────────┼────────┤
// │   `    │   * │   %    │  /|\   │  {/[   │   │  }/]   │   4    │   5    │   6    │   |    │
// ├────────┼────────┼────────┼────────┼────────┤   ├────────┼────────┼────────┼────────┼────────┤
// │   ^    │  @/#   │   $    │  \|/~  │  '/"   │   │   0    │   1    │   2    │   3    │   !    │
// └────────┴────────┴────────┴────────┴────────┘   └────────┴────────┴────────┴────────┴────────┘
//                   ┌────────┬────────┬────────┐   ┌────────┬────────┬────────┐
//                   │  trns  │  trns  │  trns  │   │  trns  │  trns  │  trns  │
//                   └────────┴────────┴────────┘   └────────┴────────┴────────┘
[SYMB] = LAYOUT_minimalist(
    KC_EXLM, KC_PPLS,         TD(TD_HYPHEN), KC_EQL,           TD(TD_BRACKET),       TD(TD_CLOSE_BRACKET), KC_7,    KC_8,    KC_9, S(KC_7),
    KC_GRV,  S(KC_8),         S(KC_5),       TD(TD_BACKSLASH), TD(TD_CURLY),         TD(TD_CLOSE_CURLY),   KC_4,    KC_5,    KC_6, S(KC_BSLS),
    S(KC_6), TD(TD_AT_SHARP), S(KC_4),       TD(TD_HASH),      TD(TD_QUOTDOUBLE),    KC_0,                 KC_1,    KC_2,    KC_3, S(KC_1),
                              KC_TRNS,       KC_TRNS,          KC_TRNS,              KC_TRNS,              KC_TRNS, KC_TRNS
),

// ARROW
// ┌────────┬────────┬────────┬────────┬────────┐   ┌────────┬────────┬────────┬────────┬────────┐
// │  trns  │  trns  │TG:MOUSE│  trns  │  trns  │   │  HOME  │  PGDN  │  PGUP  │  END   │  F12   │
// ├────────┼────────┼────────┼────────┼────────┤   ├────────┼────────┼────────┼────────┼────────┤
// │  trns  │  trns  │  trns  │  trns  │  trns  │   │  LEFT  │  DOWN  │   UP   │ RIGHT  │  INT4  │
// ├────────┼────────┼────────┼────────┼────────┤   ├────────┼────────┼────────┼────────┼────────┤
// │  BOOT  │ OS_MAC │ OS_WIN │ OS_LIN │  trns  │   │ G(LEFT)│ G(DOWN)│  G(UP) │G(RIGHT)│  trns  │
// └────────┴────────┴────────┴────────┴────────┘   └────────┴────────┴────────┴────────┴────────┘
//                   ┌────────┬────────┬────────┐   ┌────────┬────────┬────────┐
//                   │  trns  │  trns  │  trns  │   │  trns  │  trns  │  trns  │
//                   └────────┴────────┴────────┘   └────────┴────────┴────────┘
[ARROW] = LAYOUT_minimalist(
    KC_TRNS, KC_TRNS, TG(MOUSE),  KC_TRNS, KC_TRNS,      KC_HOME,       KC_PGDN,       KC_PGUP,      KC_END,         KC_F12,
    KC_TRNS, KC_TRNS, KC_TRNS,    KC_TRNS, KC_TRNS,      KC_LEFT,       KC_DOWN,       KC_UP,        KC_RIGHT,       KC_INT4,
    QK_BOOT, OS_MAC,  OS_WIN,     OS_LIN,  KC_TRNS,      LGUI(KC_LEFT), LGUI(KC_DOWN), LGUI(KC_UP),  LGUI(KC_RIGHT), KC_TRNS,
                      KC_TRNS,    KC_TRNS, KC_TRNS,      KC_TRNS,       KC_TRNS,       KC_TRNS
),

// MOUSE
// ┌────────┬────────┬────────┬────────┬────────┐   ┌────────┬────────┬────────┬────────┬────────┐
// │  trns  │TG:MOUSE│TG:MOUSE│  trns  │  trns  │   │  trns  │  trns  │  trns  │  trns  │  trns  │
// ├────────┼────────┼────────┼────────┼────────┤   ├────────┼────────┼────────┼────────┼────────┤
// │  trns  │  trns  │  BTN3  │  trns  │GUI/BSP │   │  trns  │  trns  │  trns  │  trns  │  trns  │
// ├────────┼────────┼────────┼────────┼────────┤   ├────────┼────────┼────────┼────────┼────────┤
// │  BOOT  │  trns  │  trns  │  trns  │  trns  │   │  trns  │  trns  │  trns  │  trns  │  trns  │
// └────────┴────────┴────────┴────────┴────────┘   └────────┴────────┴────────┴────────┴────────┘
//                   ┌────────┬────────┬────────┐   ┌────────┬────────┬────────┐
//                   │  trns  │  BTN1  │  BTN2  │   │  trns  │  trns  │  trns  │
//                   └────────┴────────┴────────┘   └────────┴────────┴────────┘
[MOUSE] = LAYOUT_minimalist(
    KC_TRNS, TG(MOUSE),  TG(MOUSE),  KC_TRNS, KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    KC_TRNS, KC_TRNS,    MS_BTN3,    KC_TRNS, CMDBACK,      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
    QK_BOOT, KC_TRNS,    KC_TRNS,    KC_TRNS, KC_TRNS,      KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                         KC_TRNS,    MS_BTN1, MS_BTN2,      KC_TRNS, KC_TRNS, KC_TRNS
),

// FUNC
// ┌────────┬────────┬────────┬────────┬────────┐   ┌────────┬────────┬────────┬────────┬────────┐
// │   F1   │   F2   │   F3   │   F4   │   F5   │   │   F6   │   F7   │   F8   │   F9   │  F10   │
// ├────────┼────────┼────────┼────────┼────────┤   ├────────┼────────┼────────┼────────┼────────┤
// │  F11   │  trns  │  trns  │  trns  │  trns  │   │  trns  │  trns  │  trns  │  trns  │  F12   │
// ├────────┼────────┼────────┼────────┼────────┤   ├────────┼────────┼────────┼────────┼────────┤
// │  trns  │  trns  │  trns  │  trns  │  trns  │   │  trns  │  trns  │  trns  │  trns  │  trns  │
// └────────┴────────┴────────┴────────┴────────┘   └────────┴────────┴────────┴────────┴────────┘
//                   ┌────────┬────────┬────────┐   ┌────────┬────────┬────────┐
//                   │  trns  │  trns  │  trns  │   │  trns  │  trns  │  trns  │
//                   └────────┴────────┴────────┘   └────────┴────────┴────────┘
[FUNC] = LAYOUT_minimalist(
    KC_F1,   KC_F2,    KC_F3,    KC_F4,    KC_F5,        KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,
    KC_F11,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,      KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_F12,
    KC_TRNS, KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,      KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,  KC_TRNS,
                       KC_TRNS,  KC_TRNS,  KC_TRNS,      KC_TRNS,  KC_TRNS,  KC_TRNS
),

};
