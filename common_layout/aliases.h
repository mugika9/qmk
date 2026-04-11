#pragma once

enum layers {
    BASE_MAC,  // 0 — active when macOS/iOS detected
    BASE_WIN,  // 1 — active when Windows detected
    BASE_LIN,  // 2 — active when Linux/unknown detected
    SYMB,      // 3
    ARROW,     // 4
    MOUSE,     // 5
    FUNC       // 6
};

static inline bool is_mac(void) {
    return default_layer_state & ((layer_state_t)1 << BASE_MAC);
}

static inline bool is_win(void) {
    return default_layer_state & ((layer_state_t)1 << BASE_WIN);
}

static inline bool is_lin(void) {
    return default_layer_state & ((layer_state_t)1 << BASE_LIN);
}

enum custom_keycodes {
#ifdef ORYX_CONFIGURATOR
    VRSN = EZ_SAFE_RANGE,
#else
    VRSN = SAFE_RANGE,
#endif
    RGB_SLD,
    OS_MAC,
    OS_WIN,
    OS_LIN,
};

#define SCMDJ_MAC MT(MOD_LSFT | MOD_LGUI, KC_J)
#define SCMDJ_WIN MT(MOD_LSFT | MOD_LCTL, KC_J)

#define CTAB      MT(MOD_LCTL, KC_TAB)
#define LOWTAB    LT(SYMB, KC_TAB)
#define LOWK      MT(MOD_LGUI, KC_K)
#define LOWD      MT(MOD_LGUI, KC_D)
#define ARRF      LT(ARROW, KC_F)
#define ALT_S     MT(MOD_LALT, KC_S)
#define ALT_L     MT(MOD_LALT, KC_L)
#define C_A       MT(MOD_LCTL, KC_A)
#define C_SCLN    MT(MOD_RCTL, KC_SCLN)
#define SSPACE    MT(MOD_LSFT, KC_SPC)
#define CMDALTS   MT(MOD_LGUI, KC_F20)
#define CMDBACK   MT(MOD_LGUI, KC_BSPC)
#define SV        MT(MOD_LSFT, KC_V)
#define SM        MT(MOD_RSFT, KC_M)
#define LSFT_Z    MT(MOD_LSFT, KC_Z)
#define LSFT_SLSH MT(MOD_LSFT, KC_SLSH)
#define FUNCX     LT(FUNC, KC_X)
#define FUNCDOT   LT(FUNC, KC_DOT)
#define STAB      S(KC_TAB)
