#include QMK_KEYBOARD_H
#include "version.h"
#include "formatter.h"

enum layers {
    BASE, // default layer
    COLE, // default layer
    SYMB, // symbols
    ARROW,
    MOUSE // MOUSE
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
tap_dance_action_t tap_dance_actions[] = {
  //Tap once for Esc, twice for Caps Lock
  [TD_BRACKET]  = ACTION_TAP_DANCE_DOUBLE(S(KC_9), S(KC_COMM)),
  [TD_CURLY] = ACTION_TAP_DANCE_DOUBLE(S(KC_LBRC), KC_LBRC),
  [TD_CLOSE_BRACKET] = ACTION_TAP_DANCE_DOUBLE(S(KC_0), S(KC_DOT)),
  [TD_CLOSE_CURLY] = ACTION_TAP_DANCE_DOUBLE(S(KC_RBRC), KC_RBRC),
  [TD_QUOTDOUBLE] = ACTION_TAP_DANCE_DOUBLE(KC_QUOT, KC_DQUO),
  [TD_HYPHEN] = ACTION_TAP_DANCE_DOUBLE(KC_MINS, KC_UNDS),
  [TD_BACKSLASH] = ACTION_TAP_DANCE_DOUBLE(KC_SLSH, KC_BSLS),
  [TD_ESC_CAPS] = ACTION_TAP_DANCE_DOUBLE(KC_ESC, KC_CAPS),
  [TD_AT_SHARP] = ACTION_TAP_DANCE_DOUBLE(S(KC_2),S(KC_3)),
  [TD_HASH] = ACTION_TAP_DANCE_DOUBLE(KC_NUBS, S(KC_GRV)),
  [TD_TAB] = ACTION_TAP_DANCE_DOUBLE(KC_TAB, S(KC_TAB)),
  [TD_HEN] = ACTION_TAP_DANCE_DOUBLE(KC_LNG2, KC_LNG1)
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
#define SZ MT(MOD_LSFT, KC_Z)
#define SSLSH MT(MOD_LSFT, KC_SLSH)

#define STAB S(KC_TAB)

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
    UJ_ENTER,
    JK_ESCAPE,
    RF_TAB,
    OI_ENTER,
    CDOT_ENTER,
    OP_STAB,
    WE_ESCAPE,
    JM_DELETE,

    // Colemak Variant
    /*TM_ENTER,*/
    /*NE_ESCAPE,*/

    COMBO_LENGTH,
};
uint16_t COMBO_LEN = COMBO_LENGTH;

const uint16_t PROGMEM uj_combo[] = {KC_U, SCMDJ, COMBO_END};
const uint16_t PROGMEM jk_combo[] = {LOWK, SCMDJ, COMBO_END};
const uint16_t PROGMEM rf_combo[] = {KC_R, ARRF, COMBO_END};
const uint16_t PROGMEM oi_combo[] = {KC_O, KC_I, COMBO_END};
const uint16_t PROGMEM cdot_combo[] = {KC_COMM, KC_DOT, COMBO_END};
const uint16_t PROGMEM op_combo[] = {KC_O, KC_P, COMBO_END};
const uint16_t PROGMEM we_combo[] = {KC_W, KC_E, COMBO_END};
const uint16_t PROGMEM jm_combo[] = {SCMDJ, SM, COMBO_END};
// Colemak
/*const uint16_t PROGMEM tm_combo[] = {ARRT, SCMDN, COMBO_END};*/
/*const uint16_t PROGMEM ne_combo[] = {SCMDN, LOWE, COMBO_END};*/


combo_t key_combos[] = {
  [UJ_ENTER] = COMBO(uj_combo, KC_ENT),
  [JK_ESCAPE] = COMBO(jk_combo, KC_ESC),
  [RF_TAB] = COMBO(rf_combo, KC_TAB),
  [OI_ENTER] = COMBO(oi_combo, KC_ENT),
  [CDOT_ENTER] = COMBO(cdot_combo, KC_ENT),
  [OP_STAB] = COMBO(op_combo, STAB),
  [WE_ESCAPE] = COMBO(we_combo, KC_ESC),
  [JM_DELETE] = COMBO(jm_combo, KC_DEL),
  /*[TM_ENTER] = COMBO(tm_combo, KC_ENT),*/
  /*[NE_ESCAPE] = COMBO(ne_combo, KC_ESC),*/
};


void leader_on_windows(void) {
    bool succeed = true;
    if (leader_sequence_one_key(KC_F)) {
        // Leader, f => Types the below string
        SEND_STRING("QMK is awesome.");
    }
    else if (leader_sequence_one_key(KC_H)) {
        tap_code16(LALT(KC_H));
    }
    else if (leader_sequence_one_key(KC_J)) {
        tap_code16(LALT(KC_J));
    }
    else if (leader_sequence_one_key(KC_K)) {
        tap_code16(LALT(KC_K));
    }
    else if (leader_sequence_one_key(KC_L)) {
        tap_code16(LALT(KC_L));
    }
    else if (leader_sequence_one_key(KC_C)) {
        set_oneshot_mods(MOD_BIT(KC_LCTL));
    }
    else {
        succeed = false;
    }

    if (!succeed) {
        tap_code16(KC_F20);
    }

}

void leader_on_mac(void) {
    bool succeed = true;
    if (leader_sequence_one_key(KC_F)) {
        // Leader, f => Types the below string
        SEND_STRING("QMK is awesome.");
    }
    else if (leader_sequence_one_key(KC_H)) {
        tap_code16(LSFT(LALT(KC_K)));
    }
    else if (leader_sequence_one_key(KC_J)) {
        tap_code16(LSFT(LALT(KC_J)));
    }
    else if (leader_sequence_one_key(KC_K)) {
        tap_code16(LSFT(LALT(KC_K)));
    }
    else if (leader_sequence_one_key(KC_L)) {
        tap_code16(LSFT(LALT(KC_J)));
    }
    else if (leader_sequence_one_key(KC_C)) {
        set_oneshot_mods(MOD_BIT(KC_LGUI));
    }
    else {
        succeed = false;
    }

    if (!succeed) {
        tap_code16(KC_F20);
    }

}


void leader_start_user(void) {
}

void leader_end_user(void) {
    switch (detected_host_os()) {
        case OS_MACOS:
            leader_on_mac();
            break;
        case OS_IOS:
            leader_on_mac();
            break;
            break;
        case OS_WINDOWS:
            leader_on_windows();
            break;
        case OS_LINUX:
            leader_on_windows();
            break;
        case OS_UNSURE:
            leader_on_windows();
            break;
    }
}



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
    [BASE] = LAYOUT_minimalist(
            // left hand
            KC_Q,        KC_W,          KC_E,    KC_R,    KC_T,                      KC_Y,    KC_U,    KC_I,    KC_O,              KC_P,
            C_A,         ALT_S,         LOWD,    ARRF,    KC_G,                      KC_H,    SCMDJ,   LOWK,   ALT_L,             C_SCLN,
            SZ,        KC_X,          KC_C,    SV,      KC_B,                      KC_N,     SM,    KC_COMM, KC_DOT,              SSLSH,
                                        KC_NO, CMDBACK,  LOWTAB,                     SSPACE, CMDALTS, KC_NO
            ),





    [COLE] = LAYOUT_minimalist(
            // left hand
            KC_Q,        KC_W,          KC_F,    KC_P,    KC_B,              KC_J,    KC_L,    KC_U,    KC_Y,    KC_SCLN,
            C_A,         ALT_R,         LOWS,    ARRT,    KC_G,              KC_M,    SCMDN,   LOWE,   ALT_I,    C_O,
            KC_Z,        KC_X,          KC_C,    SD,      KC_V,              KC_K,     SH,    KC_COMM, KC_DOT,   KC_SLSH,
                                        KC_NO, CMDBACK,  LOWTAB,                     SSPACE, CMDALTS, KC_NO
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
[SYMB] = LAYOUT_minimalist(
  // left hand
   KC_EXLM, KC_PPLS,         TD(TD_HYPHEN), KC_EQL,          TD(TD_BRACKET),         TD(TD_CLOSE_BRACKET),  KC_7,    KC_8,    KC_9,    S(KC_7),
   KC_GRV,  S(KC_8),         S(KC_5),       TD(TD_BACKSLASH), TD(TD_CURLY),            TD(TD_CLOSE_CURLY),    KC_4,    KC_5,    KC_6,    S(KC_BSLS),
   S(KC_6), TD(TD_AT_SHARP),  S(KC_4),       TD(TD_HASH),      TD(TD_QUOTDOUBLE),      KC_0,                  KC_1,    KC_2,    KC_3,    S(KC_1),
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
[ARROW] = LAYOUT_minimalist(
  // left hand
   TG(COLE), KC_TRNS, TG(MOUSE), KC_TRNS, KC_TRNS,        KC_HOME, KC_PGDN,  KC_PGUP, KC_END, KC_F12,
   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,        KC_LEFT, KC_DOWN, KC_UP, KC_RIGHT, KC_INT4,
   QK_BOOT, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,       LGUI(KC_LEFT), LGUI(KC_DOWN), LGUI(KC_UP), LGUI(KC_RIGHT), KC_TRNS,
                      KC_TRNS, KC_TRNS, KC_TRNS,     KC_TRNS, KC_TRNS, KC_TRNS
),

[MOUSE] = LAYOUT_minimalist(
  // left hand
   KC_TRNS, TG(MOUSE), TG(MOUSE), KC_TRNS, KC_TRNS,        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
   KC_TRNS, KC_TRNS, KC_BTN3, KC_TRNS, CMDBACK,        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
   QK_BOOT, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,       KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                      KC_TRNS, KC_BTN1, KC_BTN2,     KC_TRNS, KC_TRNS, KC_TRNS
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
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        switch (keycode) {
            case VRSN:
                SEND_STRING (QMK_KEYBOARD "/" QMK_KEYMAP " @ " QMK_VERSION);
                return false;
            case CMDALTS:
                if (record->tap.count && record->event.pressed) {
                    leader_start();
                    return false;        // Return false to ignore further processing of key
                }
                break;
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

/*This handle permissive hold for home row key modifier */
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case CMDBACK:
        case C_O:
        case C_A:
        case C_SCLN:
        case LOWTAB:
            return false;
        default:
            return true;
    }
}



uint16_t get_combo_term(uint16_t index, combo_t *combo) {
    // or with combo index, i.e. its name from enum.
    switch (index) {
        case WE_ESCAPE:
            return 0;
        case OI_ENTER:
        case OP_STAB:
            return 1;
    }

    return COMBO_TERM;
}


