#include QMK_KEYBOARD_H
#include "version.h"

enum layers {
    BASE, // default layer
    COLE, // default layer
    SYMB, // symbols
    ARROW,
    MDIA,  // media keys
};

enum {
  TD_BRACKET= 0,
  TD_CURLY = 1,
  TD_CLOSE_BRACKET = 2,
  TD_CLOSE_CURLY = 3,
  TD_QUOTDOUBLE = 4,
  TD_HYPHEN = 5,
  TD_BACKSLASH = 6,
  TD_ESC_CAPS = 7,
  TD_AT_SHARP = 8,
  TD_HASH = 9,
  TD_TAB = 10,
  TD_HEN = 11
};


//Tap Dance Definitions
qk_tap_dance_action_t tap_dance_actions[] = {
  //Tap once for Esc, twice for Caps Lock
  [TD_BRACKET]  = ACTION_TAP_DANCE_DOUBLE(S(KC_9), S(KC_COMM)),
  [TD_CURLY] = ACTION_TAP_DANCE_DOUBLE(S(KC_LBRC), KC_LBRC),
  [TD_CLOSE_BRACKET] = ACTION_TAP_DANCE_DOUBLE(S(KC_0), S(KC_DOT)),
  [TD_CLOSE_CURLY] = ACTION_TAP_DANCE_DOUBLE(S(KC_RBRC), KC_RBRC),
  [TD_QUOTDOUBLE] = ACTION_TAP_DANCE_DOUBLE(KC_QUOT, S(KC_QUOT)),
  [TD_HYPHEN] = ACTION_TAP_DANCE_DOUBLE(KC_MINS, S(KC_MINS)),
  [TD_BACKSLASH] = ACTION_TAP_DANCE_DOUBLE(KC_SLSH, KC_BSLS),
  [TD_ESC_CAPS] = ACTION_TAP_DANCE_DOUBLE(KC_ESC, KC_CAPS),
  [TD_AT_SHARP] = ACTION_TAP_DANCE_DOUBLE(S(KC_2),S(KC_3)),
  [TD_HASH] = ACTION_TAP_DANCE_DOUBLE(KC_JYEN, S(KC_GRV)),
  [TD_TAB] = ACTION_TAP_DANCE_DOUBLE(KC_TAB, S(KC_TAB)),
  [TD_HEN] = ACTION_TAP_DANCE_DOUBLE(KC_LANG2, KC_LANG1)
};


#define CTAB MT(MOD_LCTL, KC_TAB)
#define LOWTAB LT(SYMB, KC_TAB)
#define LOWK LT(SYMB, KC_K)
#define LOWD LT(SYMB, KC_D)
#define ARRF LT(ARROW, KC_F)
#define ALT_S MT(MOD_LALT, KC_S)
#define ALT_L MT(MOD_LALT, KC_L)
#define C_A MT(MOD_LCTL, KC_A)
#define C_SCLN MT(MOD_RCTL, KC_SCLN)
#define SSPACE MT(MOD_LSFT, KC_SPC)
#define CMDALTS MT(MOD_LGUI, KC_F20)
#define CMDBACK MT(MOD_LGUI, KC_BSPC)
#define SCMDJ MT(MOD_LSFT | MOD_LGUI, KC_J)
#define SV MT(MOD_LSFT, KC_V)
#define SM MT(MOD_RSFT, KC_M)

// Terminal switching
#define SCTLTAB RCS(KC_TAB)

/* For Colemak  */
#define ALT_R MT(MOD_LALT, KC_R)
#define LOWS LT(SYMB, KC_S)
#define ARRT LT(ARROW, KC_T)
#define SD MT(MOD_LSFT, KC_D)

#define SH MT(MOD_RSFT, KC_H)
#define SCMDN MT(MOD_LSFT | MOD_LGUI, KC_N)
#define LOWE LT(SYMB, KC_E)
#define ALT_I MT(MOD_LALT, KC_I)
#define C_O MT(MOD_RCTL, KC_O)

enum custom_keycodes {
#ifdef ORYX_CONFIGURATOR
  VRSN = EZ_SAFE_RANGE,
#else
  VRSN = SAFE_RANGE,
#endif
  RGB_SLD
};


enum myCombos {
    FJ_ENTER,
    JK_ESCAPE,
    JKL_SCTLTAB,

    // Colemak Variant
    TM_ENTER,
    NE_ESCAPE,
    NEI_SCTLTAB,

    HAMMER_LEADER,

    COMBO_LENGTH,
};
uint16_t COMBO_LEN = COMBO_LENGTH;

const uint16_t PROGMEM fj_combo[] = {ARRF, SCMDJ, COMBO_END};
const uint16_t PROGMEM jk_combo[] = {SCMDJ, LOWK, COMBO_END};
const uint16_t PROGMEM jkl_combo[] = {SCMDJ, LOWK, ALT_L, COMBO_END};
// Colemak
const uint16_t PROGMEM tm_combo[] = {ARRT, SCMDN, COMBO_END};
const uint16_t PROGMEM ne_combo[] = {SCMDN, LOWE, COMBO_END};
const uint16_t PROGMEM nei_combo[] = {SCMDN, LOWE, ALT_I, COMBO_END};

const uint16_t PROGMEM hammer_combo[] = {SSPACE, LOWTAB, COMBO_END};

combo_t key_combos[] = {
  [FJ_ENTER] = COMBO(fj_combo, KC_ENT),
  [JK_ESCAPE] = COMBO(jk_combo, KC_ESC),
  [JKL_SCTLTAB] = COMBO(jkl_combo, SCTLTAB),
  [TM_ENTER] = COMBO(tm_combo, KC_ENT),
  [NE_ESCAPE] = COMBO(ne_combo, KC_ESC),
  [NEI_SCTLTAB] = COMBO(nei_combo, SCTLTAB),
  [HAMMER_LEADER] = COMBO(hammer_combo, LALT(KC_SPC)),
};


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
/* Keymap 0: Basic layer
 *
 * ,--------------------------------------------------.           ,--------------------------------------------------.
 * |   =    |   1  |   2  |   3  |   4  |   5  | LEFT |           | RIGHT|   6  |   7  |   8  |   9  |   0  |   -    |
 * |--------+------+------+------+------+-------------|           |------+------+------+------+------+------+--------|
 * | Del    |   Q  |   W  |   E  |   R  |   T  |  L1  |           |  L1  |   Y  |   U  |   I  |   O  |   P  |   \    |
 * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
 * | BkSp   |   A  |   S  |   D  |   F  |   G  |------|           |------|   H  |   J  |   K  |   L  |; / L2|' / Cmd |
 * |--------+------+------+------+------+------| Hyper|           | Meh  |------+------+------+------+------+--------|
 * | LShift |Z/Ctrl|   X  |   C  |   V  |   B  |      |           |      |   N  |   M  |   ,  |   .  |//Ctrl| RShift |
 * `--------+------+------+------+------+-------------'           `-------------+------+------+------+------+--------'
 *   |Grv/L1|  '"  |AltShf| Left | Right|                                       |  Up  | Down |   [  |   ]  | ~L1  |
 *   `----------------------------------'                                       `----------------------------------'
 *                                        ,-------------.       ,-------------.
 *                                        | App  | LGui |       | Alt  |Ctrl/Esc|
 *                                 ,------|------|------|       |------+--------+------.
 *                                 |      |      | Home |       | PgUp |        |      |
 *                                 | Space|Backsp|------|       |------|  Tab   |Enter |
 *                                 |      |ace   | End  |       | PgDn |        |      |
 *                                 `--------------------'       `----------------------'
 */
[BASE] = LAYOUT_ergodox_pretty(
  // left hand
  KC_ESC,          KC_1,        KC_2,          KC_3,    KC_4,    KC_5,    KC_LEFT,              KC_RGHT,      KC_6,    KC_7,    KC_8,    KC_9,              KC_0,           S(KC_TAB),
  KC_ESC,          KC_Q,        KC_W,          KC_E,    KC_R,    KC_T,    TG(SYMB),             TG(SYMB),     KC_Y,    KC_U,    KC_I,    KC_O,              KC_P,           S(KC_TAB),
  CTAB,            C_A,         ALT_S,         LOWD,    ARRF,    KC_G,                                        KC_H,    SCMDJ,   LOWK,   ALT_L,             C_SCLN,    GUI_T(KC_QUOT),
  KC_LSFT,         KC_Z,        KC_X,          KC_C,    SV,    KC_B,    ALL_T(KC_NO),         MEH_T(KC_NO),  KC_N,     SM,    KC_COMM, KC_DOT,           KC_SLSH,           KC_ENT,
  LT(SYMB,KC_GRV), KC_QUOT,     LALT(KC_LSFT), KC_LEFT, CMDBACK,                                              CMDALTS,   TD(TD_HEN), KC_LBRC, KC_RBRC, TT(SYMB),
                                                           ALT_T(KC_APP), KC_LGUI,                 TG(COLE), CTL_T(KC_ESC),
                                                                          KC_HOME,                 KC_PGUP,
                                                         LOWTAB, LOWTAB, KC_END,                  KC_PGDN, LALT(KC_SPC), SSPACE
),





[COLE] = LAYOUT_ergodox_pretty(
  // left hand
  KC_ESC,          KC_1,        KC_2,          KC_3,    KC_4,    KC_5,    KC_LEFT,              KC_RGHT,      KC_6,    KC_7,    KC_8,    KC_9,              KC_0,           S(KC_TAB),
  KC_ESC,          KC_Q,        KC_W,          KC_F,    KC_P,    KC_B,    TG(SYMB),             TG(SYMB),     KC_J,    KC_L,    KC_U,    KC_Y,              KC_SCLN,        S(KC_TAB),
  CTAB,            C_A,         ALT_R,         LOWS,    ARRT,    KC_G,                                        KC_M,    SCMDN,   LOWE,   ALT_I,              C_O,       GUI_T(KC_QUOT),
  KC_LSFT,         KC_Z,        KC_X,          KC_C,    SD,      KC_V,    ALL_T(KC_NO),         MEH_T(KC_NO), KC_K,     SH,    KC_COMM, KC_DOT,           KC_SLSH,           KC_ENT,
  LT(SYMB,KC_GRV), KC_QUOT,     LALT(KC_LSFT), KC_LEFT, CMDBACK,                                              CMDALTS,   KC_DOWN, KC_LBRC, KC_RBRC, TT(SYMB),
                                                           ALT_T(KC_APP), KC_LGUI,                KC_TRNS, CTL_T(KC_ESC),
                                                                          KC_HOME,                KC_PGUP,
                                                         LOWTAB, LOWTAB, KC_END,                  KC_PGDN, TD(TD_HEN), SSPACE
),






/* Keymap 1: Symbol Layer
 *
 * ,---------------------------------------------------.           ,--------------------------------------------------.
 * |Version  |  F1  |  F2  |  F3  |  F4  |  F5  |      |           |      |  F6  |  F7  |  F8  |  F9  |  F10 |   F11  |
 * |---------+------+------+------+------+------+------|           |------+------+------+------+------+------+--------|
 * |         |   !  |   @  |   {  |   }  |   |  |      |           |      |   Up |   7  |   8  |   9  |   *  |   F12  |
 * |---------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
 * |         |   #  |   $  |   (  |   )  |   `  |------|           |------| Down |   4  |   5  |   6  |   +  |        |
 * |---------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
 * |         |   %  |   ^  |   [  |   ]  |   ~  |      |           |      |   &  |   1  |   2  |   3  |   \  |        |
 * `---------+------+------+------+------+-------------'           `-------------+------+------+------+------+--------'
 *   | EPRM  |      |      |      |      |                                       |      |    . |   0  |   =  |      |
 *   `-----------------------------------'                                       `----------------------------------'
 *                                        ,-------------.       ,-------------.
 *                                        |Animat|      |       |Toggle|Solid |
 *                                 ,------|------|------|       |------+------+------.
 *                                 |Bright|Bright|      |       |      |Hue-  |Hue+  |
 *                                 |ness- |ness+ |------|       |------|      |      |
 *                                 |      |      |      |       |      |      |      |
 *                                 `--------------------'       `--------------------'
 */
[SYMB] = LAYOUT_ergodox_pretty(
  // left hand
  VRSN,    KC_F1,   KC_F2,           KC_F3,         KC_F4,            KC_F5,             KC_TRNS,     KC_TRNS, KC_F6,                 KC_F7,   KC_F8,   KC_F9,   KC_F10,     KC_F11,
  KC_TRNS, KC_EXLM, KC_PPLS,         TD(TD_HYPHEN), KC_PEQL,          TD(TD_BRACKET),    KC_TRNS,     KC_TRNS, TD(TD_CLOSE_BRACKET),  KC_7,    KC_8,    KC_9,    S(KC_7),    KC_F12,
  KC_TRNS, KC_GRV,  S(KC_8),         S(KC_5),       TD(TD_BACKSLASH), TD(TD_CURLY),                            TD(TD_CLOSE_CURLY),    KC_4,    KC_5,    KC_6,    S(KC_BSLS), KC_TRNS,
  KC_TRNS, S(KC_6), TD(TD_AT_SHARP),  S(KC_4),       TD(TD_HASH),      TD(TD_QUOTDOUBLE), KC_TRNS,     KC_TRNS, KC_0,                  KC_1,    KC_2,    KC_3,    S(KC_1),    KC_TRNS,
  EEP_RST, KC_TRNS, KC_TRNS,         KC_TRNS,       KC_TRNS,                                                                          KC_TRNS, KC_DOT,  KC_0,    KC_EQL,     KC_TRNS,
                                                              RGB_MOD, KC_TRNS,     RGB_TOG, RGB_SLD,
                                                                       KC_TRNS,     KC_TRNS,
                                                     KC_TRNS, KC_TRNS, KC_TRNS,     KC_TRNS, KC_TRNS, KC_TRNS
),
/* Keymap 2: Media and mouse keys
 *
 * ,--------------------------------------------------.           ,--------------------------------------------------.
 * |        |      |      |      |      |      |      |           |      |      |      |      |      |      |        |
 * |--------+------+------+------+------+-------------|           |------+------+------+------+------+------+--------|
 * |        |      |      | MsUp |      |      |      |           |      |      |      |      |      |      |        |
 * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
 * |        |      |MsLeft|MsDown|MsRght|      |------|           |------|      |      |      |      |      |  Play  |
 * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
 * |        |      |      |      |      |      |      |           |      |      |      | Prev | Next |      |        |
 * `--------+------+------+------+------+-------------'           `-------------+------+------+------+------+--------'
 *   |      |      |      | Lclk | Rclk |                                       |VolUp |VolDn | Mute |      |      |
 *   `----------------------------------'                                       `----------------------------------'
 *                                        ,-------------.       ,-------------.
 *                                        |      |      |       |      |      |
 *                                 ,------|------|------|       |------+------+------.
 *                                 |      |      |      |       |      |      |Brwser|
 *                                 |      |      |------|       |------|      |Back  |
 *                                 |      |      |      |       |      |      |      |
 *                                 `--------------------'       `--------------------'
 */
[ARROW] = LAYOUT_ergodox_pretty(
  // left hand
  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,     KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,     KC_TRNS, KC_HOME, KC_PGUP,  KC_PGDN, KC_END, KC_TRNS, KC_TRNS,
  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,                       KC_LEFT, KC_DOWN, KC_UP, KC_RIGHT, KC_TRNS, KC_MPLY,
  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,     KC_TRNS, LGUI(KC_LEFT), LGUI(KC_DOWN), LGUI(KC_UP), LGUI(KC_RIGHT), KC_TRNS, KC_TRNS,
  QK_BOOT, KC_TRNS, KC_TRNS, KC_BTN1, KC_BTN2,                                         KC_VOLU, KC_VOLD, KC_MUTE, KC_TRNS, KC_TRNS,

                                               KC_TRNS, KC_TRNS,     KC_TRNS, KC_TRNS,
                                                        KC_TRNS,     KC_TRNS,
                                      KC_TRNS, KC_TRNS, KC_TRNS,     KC_TRNS, KC_TRNS, KC_TRNS
),
/* Keymap 2: Media and mouse keys
 *
 * ,--------------------------------------------------.           ,--------------------------------------------------.
 * |        |      |      |      |      |      |      |           |      |      |      |      |      |      |        |
 * |--------+------+------+------+------+-------------|           |------+------+------+------+------+------+--------|
 * |        |      |      | MsUp |      |      |      |           |      |      |      |      |      |      |        |
 * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
 * |        |      |MsLeft|MsDown|MsRght|      |------|           |------|      |      |      |      |      |  Play  |
 * |--------+------+------+------+------+------|      |           |      |------+------+------+------+------+--------|
 * |        |      |      |      |      |      |      |           |      |      |      | Prev | Next |      |        |
 * `--------+------+------+------+------+-------------'           `-------------+------+------+------+------+--------'
 *   |      |      |      | Lclk | Rclk |                                       |VolUp |VolDn | Mute |      |      |
 *   `----------------------------------'                                       `----------------------------------'
 *                                        ,-------------.       ,-------------.
 *                                        |      |      |       |      |      |
 *                                 ,------|------|------|       |------+------+------.
 *                                 |      |      |      |       |      |      |Brwser|
 *                                 |      |      |------|       |------|      |Back  |
 *                                 |      |      |      |       |      |      |      |
 *                                 `--------------------'       `--------------------'
 */
[MDIA] = LAYOUT_ergodox_pretty(
  // left hand
  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,     KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
  KC_TRNS, KC_TRNS, KC_TRNS, KC_MS_U, KC_TRNS, KC_TRNS, KC_TRNS,     KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
  KC_TRNS, KC_TRNS, KC_MS_L, KC_MS_D, KC_MS_R, KC_TRNS,                       KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_MPLY,
  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,     KC_TRNS, KC_TRNS, KC_TRNS, KC_MPRV, KC_MNXT, KC_TRNS, KC_TRNS,
  KC_TRNS, KC_TRNS, KC_TRNS, KC_BTN1, KC_BTN2,                                         KC_VOLU, KC_VOLD, KC_MUTE, KC_TRNS, KC_TRNS,

                                               KC_TRNS, KC_TRNS,     KC_TRNS, KC_TRNS,
                                                        KC_TRNS,     KC_TRNS,
                                      KC_TRNS, KC_TRNS, KC_TRNS,     KC_TRNS, KC_TRNS, KC_WBAK
),
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (record->event.pressed) {
    switch (keycode) {
      case VRSN:
        SEND_STRING (QMK_KEYBOARD "/" QMK_KEYMAP " @ " QMK_VERSION);
        return false;
      #ifdef RGBLIGHT_ENABLE
      case RGB_SLD:
        rgblight_mode(1);
        return false;
      #endif
    }
  }
  return true;
}

// Runs just one time when the keyboard initializes.
void keyboard_post_init_user(void) {
#ifdef RGBLIGHT_COLOR_LAYER_0
  rgblight_setrgb(RGBLIGHT_COLOR_LAYER_0);
#endif
};

// Runs whenever there is a layer state change.
layer_state_t layer_state_set_user(layer_state_t state) {
  ergodox_board_led_off();
  ergodox_right_led_1_off();
  ergodox_right_led_2_off();
  ergodox_right_led_3_off();

  uint8_t layer = get_highest_layer(state);
  switch (layer) {
      case 0:
        #ifdef RGBLIGHT_COLOR_LAYER_0
          rgblight_setrgb(RGBLIGHT_COLOR_LAYER_0);
        #endif
        break;
      case 1:
        ergodox_right_led_1_on();
        #ifdef RGBLIGHT_COLOR_LAYER_1
          rgblight_setrgb(RGBLIGHT_COLOR_LAYER_1);
        #endif
        break;
      case 2:
        ergodox_right_led_2_on();
        #ifdef RGBLIGHT_COLOR_LAYER_2
          rgblight_setrgb(RGBLIGHT_COLOR_LAYER_2);
        #endif
        break;
      case 3:
        ergodox_right_led_3_on();
        #ifdef RGBLIGHT_COLOR_LAYER_3
          rgblight_setrgb(RGBLIGHT_COLOR_LAYER_3);
        #endif
        break;
      case 4:
        ergodox_right_led_1_on();
        ergodox_right_led_2_on();
        #ifdef RGBLIGHT_COLOR_LAYER_4
          rgblight_setrgb(RGBLIGHT_COLOR_LAYER_4);
        #endif
        break;
      case 5:
        ergodox_right_led_1_on();
        ergodox_right_led_3_on();
        #ifdef RGBLIGHT_COLOR_LAYER_5
          rgblight_setrgb(RGBLIGHT_COLOR_LAYER_5);
        #endif
        break;
      case 6:
        ergodox_right_led_2_on();
        ergodox_right_led_3_on();
        #ifdef RGBLIGHT_COLOR_LAYER_6
          rgblight_setrgb(RGBLIGHT_COLOR_LAYER_6);
        #endif
        break;
      case 7:
        ergodox_right_led_1_on();
        ergodox_right_led_2_on();
        ergodox_right_led_3_on();
        #ifdef RGBLIGHT_COLOR_LAYER_7
          rgblight_setrgb(RGBLIGHT_COLOR_LAYER_7);
        #endif
        break;
      default:
        break;
    }

  return state;
};


/*This handle permissive hold for home row key modifier */
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case CMDBACK:
        case C_A:
        case C_O:
        case C_SCLN:
            return false;
        default:
            return true;
    }
}

