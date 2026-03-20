#include QMK_KEYBOARD_H
#include "version.h"
#include "formatter.h"

enum layers {
    BASE, // default layer
    COLE, // default layer
    SYMB, // symbols
    ARROW,
    MOUSE, // MOUSE
    FUNC // Function keys F1-F12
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

// Custom tap dance handler for TD_HYPHEN
void td_hyphen_finished (tap_dance_state_t *state, void *user_data) {
  if (state->count == 1) {
    tap_code(KC_MINS);
  } else if (state->count == 2) {
    tap_code16(KC_UNDS); // Use tap_code16 for keycodes with modifiers
  } else if (state->count == 3) {
    tap_code(KC_MINS);
    tap_code(KC_MINS);
  } else {
    // Default to single tap action if more taps occur (or handle differently if needed)
    tap_code(KC_MINS);
  }
}

void td_hyphen_reset (tap_dance_state_t *state, void *user_data) {
  // Reset tap count otherwise the key essentially repeats
  state->count = 0;
}


//Tap Dance Definitions
tap_dance_action_t tap_dance_actions[] = {
  //Tap once for Esc, twice for Caps Lock
  [TD_BRACKET]  = ACTION_TAP_DANCE_DOUBLE(S(KC_9), S(KC_COMM)),
  [TD_CURLY] = ACTION_TAP_DANCE_DOUBLE(S(KC_LBRC), KC_LBRC),
  [TD_CLOSE_BRACKET] = ACTION_TAP_DANCE_DOUBLE(S(KC_0), S(KC_DOT)),
  [TD_CLOSE_CURLY] = ACTION_TAP_DANCE_DOUBLE(S(KC_RBRC), KC_RBRC),
  [TD_QUOTDOUBLE] = ACTION_TAP_DANCE_DOUBLE(KC_QUOT, KC_DQUO),
  // Custom handler for hyphen/underscore/double-hyphen
  [TD_HYPHEN] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, td_hyphen_finished, td_hyphen_reset),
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
// SCMDJ defined as custom keycode below for OS-specific behavior
#define SV MT(MOD_LSFT, KC_V)
#define SM MT(MOD_RSFT, KC_M)
#define LSFT_Z MT(MOD_LSFT, KC_Z) // Renamed from FUNCZ
#define LSFT_SLSH MT(MOD_LSFT, KC_SLSH) // Renamed from FUNCSLSH
#define FUNCX LT(FUNC, KC_X) // New alias
#define FUNCDOT LT(FUNC, KC_DOT) // New alias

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
  RGB_SLD,
  SCMDJ,  // Custom mod-tap for OS-specific Shift+Cmd/Ctrl behavior
  DIG0,
  DIG1,
  DIG2,
  DIG3,
  DIG4,
  DIG5,
  DIG6,
  DIG7,
  DIG8,
  DIG9
};


enum myCombos {
    UJ_ENTER,
    JK_Y,
    RF_TAB,
    OI_ENTER,
    CDOT_ENTER,
    WE_ESCAPE,
    JM_DELETE,
    SD_Q,
    KL_P,
    DF_T,
    JK_OSM,
    DF_OSM,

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
const uint16_t PROGMEM sd_combo[] = {ALT_S, LOWD, COMBO_END};
const uint16_t PROGMEM kl_combo[] = {LOWK, ALT_L, COMBO_END};
const uint16_t PROGMEM df_combo[] = {LOWD, ARRF, COMBO_END};
const uint16_t PROGMEM jk_osm_combo[] = {SCMDJ, LOWK, COMBO_END};
const uint16_t PROGMEM df_osm_combo[] = {LOWD, ARRF, COMBO_END};
// Colemak
/*const uint16_t PROGMEM tm_combo[] = {ARRT, SCMDN, COMBO_END};*/
/*const uint16_t PROGMEM ne_combo[] = {SCMDN, LOWE, COMBO_END};*/

void process_osm_combo(void) {
    switch (detected_host_os()) {
        case OS_MACOS:
        case OS_IOS:
            set_oneshot_mods(MOD_BIT(KC_LGUI));
            break;
        case OS_WINDOWS:
        case OS_LINUX:
        case OS_UNSURE:
        default:
            set_oneshot_mods(MOD_BIT(KC_LCTL));
            break;
    }
}

void process_we_escape_combo(void) {
    if (get_oneshot_mods() != 0) {
        clear_oneshot_mods();
    } else {
        tap_code(KC_ESC);
    }
}

combo_t key_combos[] = {
  [UJ_ENTER] = COMBO(uj_combo, KC_ENT),
  [JK_Y] = COMBO(jk_combo, KC_Y),
  [RF_TAB] = COMBO(rf_combo, KC_TAB),
  [OI_ENTER] = COMBO(oi_combo, KC_ENT),
  [CDOT_ENTER] = COMBO(cdot_combo, KC_ENT),
  [WE_ESCAPE] = COMBO_ACTION(we_combo),
  [JM_DELETE] = COMBO(jm_combo, KC_DEL),
  [SD_Q] = COMBO(sd_combo, KC_GRV),
  [KL_P] = COMBO(kl_combo, KC_F20),
  [DF_T] = COMBO(df_combo, KC_T),
  [JK_OSM] = COMBO_ACTION(jk_osm_combo),
  [DF_OSM] = COMBO_ACTION(df_osm_combo),
  /*[TM_ENTER] = COMBO(tm_combo, KC_ENT),*/
  /*[NE_ESCAPE] = COMBO(ne_combo, KC_ESC),*/
};


void leader_on_windows(void) {
    bool succeed = true;
    if (leader_sequence_one_key(KC_H)) {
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
    else if (leader_sequence_one_key(KC_D)) {
        set_oneshot_mods(MOD_BIT(KC_LCTL));
    }
    else if (leader_sequence_one_key(KC_F)) {
        set_oneshot_mods(MOD_BIT(KC_LSFT) | MOD_BIT(KC_LCTL));
    }
    else if (leader_sequence_one_key(KC_Z)) {
        tap_code16(LCTL(KC_Z));
    }
    else if (leader_sequence_one_key(KC_X)) {
        tap_code16(LCTL(KC_X));
    }
    else if (leader_sequence_one_key(KC_C)) {
        tap_code16(LCTL(KC_C));
    }
    else if (leader_sequence_one_key(KC_V)) {
        tap_code16(LCTL(KC_V));
    }
    else if (leader_sequence_one_key(KC_DOT)) {
        tap_code16(KC_GRV); // Backtick
    }
    else if (leader_sequence_one_key(KC_I)) {
        tap_code16(LCTL(KC_SPC)); // Backtick
    }
    else if (leader_sequence_two_keys(KC_T, KC_S)) {
        tap_code16(KC_PSCR);
    }
    else {
        succeed = false;
    }

    if (!succeed) {
        tap_code16(KC_F20);
    }

}

// Replay codes if no matching leader sequence
const uint16_t PROGMEM replay_keys[] = {
    KC_DOT,
    KC_O,
    KC_W,
    KC_I
};

int replay_keys_length = sizeof(replay_keys) / sizeof(replay_keys[0]);

void leader_on_mac(void) {
    bool succeed = true;
    if (leader_sequence_one_key(KC_H)) {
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
    else if (leader_sequence_one_key(KC_D)) {
        set_oneshot_mods(MOD_BIT(KC_LGUI));
    }
    else if (leader_sequence_one_key(KC_F)) {
        set_oneshot_mods(MOD_BIT(KC_LSFT) | MOD_BIT(KC_LGUI));
    }
    else if (leader_sequence_one_key(KC_Z)) {
        tap_code16(LGUI(KC_Z));
    }
    else if (leader_sequence_one_key(KC_X)) {
        tap_code16(LGUI(KC_X));
    }
    else if (leader_sequence_one_key(KC_C)) {
        tap_code16(LGUI(KC_C));
    }
    else if (leader_sequence_one_key(KC_V)) {
        tap_code16(LGUI(KC_V));
    }
    else if (leader_sequence_one_key(KC_DOT)) {
        tap_code16(KC_GRV); // Backtick
    }
    else {
        succeed = false;
        int i;
        for (i = 0; i < replay_keys_length; i++) {
            if (leader_sequence_one_key(replay_keys[i])) {
                tap_code16_delay(KC_F20, 100);
                tap_code16(replay_keys[i]);
                succeed = true;
            }
        }

        if (!succeed) {
            tap_code16(KC_F20);
        }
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
            LSFT_Z,      FUNCX,         KC_C,    SV,      KC_B,                      KC_N,     SM,    KC_COMM, FUNCDOT,           LSFT_SLSH,
                                        KC_NO, CMDBACK,  LOWTAB,                     SSPACE, CMDALTS, KC_NO
            ),





    [COLE] = LAYOUT_minimalist(
            // left hand
            KC_Q,        KC_W,          KC_F,    KC_P,    KC_B,              KC_J,    KC_L,    KC_U,    KC_Y,    KC_SCLN,
            C_A,         ALT_R,         LOWS,    ARRT,    KC_G,              KC_M,    SCMDN,   LOWE,   ALT_I,    C_O,
            LSFT_Z,      FUNCX,         KC_C,    SD,      KC_V,              KC_K,     SH,    KC_COMM, FUNCDOT,           LSFT_SLSH,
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
                                 `--------------------'       `--------------------'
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
   KC_TRNS, TG(MOUSE), TG(MOUSE), KC_TRNS, KC_TRNS,        KC_TRNS, DIG7,    DIG8,    DIG9, KC_TRNS,
   KC_TRNS, KC_TRNS, MS_BTN3, KC_TRNS, CMDBACK,            KC_TRNS, DIG4,    DIG5,    DIG6, KC_TRNS,
   QK_BOOT, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,            DIG0,    DIG1,    DIG2,    DIG3,    KC_TRNS,
                      KC_TRNS, MS_BTN1, MS_BTN2,           KC_TRNS, KC_TRNS, KC_TRNS
),

[FUNC] = LAYOUT_minimalist(
  // left hand
   KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,             KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,
   KC_F11,  KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,           KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_F12,
   KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,           KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
                      KC_TRNS, KC_TRNS, KC_TRNS,           KC_TRNS, KC_TRNS, KC_TRNS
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



uint16_t last_key_pressed_time = 0;
uint16_t last_shifted_time = 0;
bool scln_emitted = false;
bool was_shifted = false;

// SCMDJ tap-hold state
static uint16_t scmdj_timer = 0;
static bool scmdj_is_held = false;
static bool scmdj_is_repeating = false;
static bool scmdj_was_tapped = false;      // Track if last SCMDJ was a tap (for repeat detection)
static uint16_t scmdj_tap_time = 0;        // When was the last J tap

bool handle_key_repeat(uint16_t keycode) {
    switch (keycode) {
        case KC_T:
            SEND_STRING("ion");
            return true;
        case ARRF:
            SEND_STRING("un ");
            return true;
        default:
            return false;

    }
}

uint16_t dig_level = 0;
float dig_origin_x = 0.0;
float dig_origin_y = 0.0;

void signal_draw_border(uint8_t quadrant) {
    tap_code16_delay(KC_F20, 50);
    tap_code16_delay(KC_S, 50);
    tap_code16_delay(KC_L, 50);

    switch (dig_level) {
        case 0:
            tap_code16_delay(KC_0, 50);
            break;
        case 1:
            tap_code16_delay(KC_1, 50);
            break;
        case 2:
            tap_code16_delay(KC_2, 50);
            break;
        case 3:
            tap_code16_delay(KC_3, 50);
            break;

    }

    tap_code16_delay(KC_F20, 50);
    tap_code16_delay(KC_S, 50);
    tap_code16_delay(KC_A, 50);

    switch (quadrant) {
        case 0:
            tap_code16_delay(KC_0, 50);
            break;
        case 1:
            tap_code16_delay(KC_1, 50);
            break;
        case 2:
            tap_code16_delay(KC_2, 50);
            break;
        case 3:
            tap_code16_delay(KC_3, 50);
            break;
        case 4:
            tap_code16_delay(KC_4, 50);
            break;
        case 5:
            tap_code16_delay(KC_5, 50);
            break;
        case 6:
            tap_code16_delay(KC_6, 50);
            break;
        case 7:
            tap_code16_delay(KC_7, 50);
            break;
        case 8:
            tap_code16_delay(KC_8, 50);
            break;
        case 9:
            tap_code16_delay(KC_9, 50);
            break;
    }

}


void dig_move_pointer(uint8_t quadrant) {
    digitizer_in_range_on();
    float x = (quadrant % 3) * 0.33 + 0.16;
    float y = (quadrant / 3)  * 0.33 + 0.16;

    // adjust according to level and origin
    float ratio = 1.0;

    switch (dig_level) {
        case 0:
            ratio = 1.0;
            break;
        case 1:
            ratio = 3.0;
            break;
        case 2:
            ratio = 9.0;
            break;
        case 3:
            ratio = 27.0;
            break;

    }

    x = dig_origin_x + (x / ratio);
    y = dig_origin_y + (y / ratio);

    // Update origin
    dig_origin_x = x - (0.16 / ratio);
    dig_origin_y = y - (0.16 / ratio);

    dig_level += 1;

    signal_draw_border(quadrant);
    if (dig_level >= 4) {
        dig_level = 0;
        dig_origin_x = 0.0;
        dig_origin_y = 0.0;
    }



    digitizer_set_position(x, y);
}


void handle_digitizer_keys(uint16_t keycode) {
    switch (keycode) {
        case DIG7:
            dig_move_pointer(0);
            break;
        case DIG8:
            dig_move_pointer(1);
            break;
        case DIG9:
            dig_move_pointer(2);
            break;
        case DIG4:
            dig_move_pointer(3);
            break;
        case DIG5:
            dig_move_pointer(4);
            break;
        case DIG6:
            dig_move_pointer(5);
            break;
        case DIG1:
            dig_move_pointer(6);
            break;
        case DIG2:
            dig_move_pointer(7);
            break;
        case DIG3:
            dig_move_pointer(8);
            break;
        case DIG0:
            dig_level = 0;
            dig_origin_x = 0.0;
            dig_origin_y = 0.0;
    }
}


bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // Handle SCMDJ - OS-specific tap-hold behavior with key repeat
    if (keycode == SCMDJ) {
        if (record->event.pressed) {
            // Check if this is a repeat press (previous SCMDJ was a tap within 300ms)
            if (scmdj_was_tapped && timer_elapsed(scmdj_tap_time) < 300) {
                // This is a repeat - register J to allow OS key repeat
                scmdj_is_repeating = true;
                register_code(KC_J);
            } else {
                // First press - start tap-hold timer
                scmdj_timer = timer_read();
                scmdj_is_held = false;
                scmdj_is_repeating = false;
                scmdj_was_tapped = false;
            }
        } else {
            // Key released
            if (scmdj_is_repeating) {
                // Was repeating - unregister J
                unregister_code(KC_J);
                scmdj_is_repeating = false;
                // Mark as tapped so next quick press can also repeat
                scmdj_was_tapped = true;
                scmdj_tap_time = timer_read();
            } else if (scmdj_is_held) {
                // Was held as modifier - unregister the mods
                unregister_mods(MOD_BIT(KC_LSFT) | MOD_BIT(KC_LGUI) | MOD_BIT(KC_LCTL));
                scmdj_was_tapped = false;  // Was a hold, not a tap
            } else if (timer_elapsed(scmdj_timer) < TAPPING_TERM) {
                // Was tapped (quick release, no other key pressed) - send J
                tap_code(KC_J);
                scmdj_was_tapped = true;
                scmdj_tap_time = timer_read();
            }
            scmdj_timer = 0;
            scmdj_is_held = false;
        }
        return false;
    }

    // If another key is pressed while SCMDJ is held (and not repeating), activate hold mode
    if (scmdj_timer && !scmdj_is_held && !scmdj_is_repeating && record->event.pressed) {
        scmdj_is_held = true;
        switch (detected_host_os()) {
            case OS_MACOS:
            case OS_IOS:
                register_mods(MOD_BIT(KC_LSFT) | MOD_BIT(KC_LGUI));
                break;
            default:  // Windows, Linux, or Unsure
                register_mods(MOD_BIT(KC_LSFT) | MOD_BIT(KC_LCTL));
                break;
        }
    }

    if (record->event.pressed) {
        // Check if we need to replace a semicolon with p
        if (scln_emitted && !was_shifted &&
            record->event.time - last_key_pressed_time < 200) {
            tap_code16(KC_BSPC);
            tap_code16(KC_P);
        }

        // Reset the semicolon flag for new keypress
        scln_emitted = false;
        was_shifted = false;

        switch (keycode) {
            case SSPACE:
                if (!record->tap.count && record->event.pressed) {
                    last_shifted_time = record->event.time;
                }
                return true;
            case VRSN:
                SEND_STRING (QMK_KEYBOARD "/" QMK_KEYMAP " @ " QMK_VERSION);
                return false;
            case CMDALTS:
                if (record->tap.count && record->event.pressed) {
                    leader_start();
                    return false;        // Return false to ignore further processing of key
                }
                break;
            case C_SCLN:
                if (record->tap.count && record->event.pressed) {
                    uint16_t last_keycode = get_last_keycode();
                    bool handled = false;
                    if (record->event.time - last_key_pressed_time < 200) {
                        handled = handle_key_repeat(last_keycode);
                    }
                    if (!handled) {
                        // Check if shift is being held
                        was_shifted = (get_mods() & MOD_MASK_SHIFT);
                        tap_code16(KC_SCLN);
                        scln_emitted = !was_shifted;
                    }
                    return false;
                }
                break;
#ifdef RGBLIGHT_ENABLE
            case RGB_SLD:
                rgblight_mode(1);
                return false;
#endif
        }
        handle_digitizer_keys(keycode);
    }
    last_key_pressed_time = record->event.time;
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
        case ALT_S:
        case LOWTAB:
            return false;
        default:
            return true;
    }
}

void process_combo_event(uint16_t combo_index, bool pressed) {
    switch (combo_index) {
        case JK_OSM:
        case DF_OSM:
            if (pressed) {
                process_osm_combo();
            }
            break;
        case WE_ESCAPE:
            if (pressed) {
                process_we_escape_combo();
            }
            break;
    }
}

void post_process_record_user(uint16_t keycode, keyrecord_t *record) {


}



uint16_t get_combo_term(uint16_t index, combo_t *combo) {
    // or with combo index, i.e. its name from enum.
    switch (index) {
        case WE_ESCAPE:
            return 0;
        case OI_ENTER:
            return 1;
    }

    return COMBO_TERM;
}
