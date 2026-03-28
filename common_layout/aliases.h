#pragma once

enum layers {
    BASE,
    SYMB,
    ARROW,
    MOUSE,
    FUNC
};

enum custom_keycodes {
#ifdef ORYX_CONFIGURATOR
    VRSN = EZ_SAFE_RANGE,
#else
    VRSN = SAFE_RANGE,
#endif
    RGB_SLD,
    SCMDJ,  // Custom mod-tap for OS-specific Shift+Cmd/Ctrl behavior
};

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
