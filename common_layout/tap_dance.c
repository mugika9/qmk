enum {
    TD_BRACKET = 0,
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

static void td_hyphen_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        tap_code(KC_MINS);
    } else if (state->count == 2) {
        tap_code16(KC_UNDS);
    } else if (state->count == 3) {
        tap_code(KC_MINS);
        tap_code(KC_MINS);
    } else {
        tap_code(KC_MINS);
    }
}

static void td_hyphen_reset(tap_dance_state_t *state, void *user_data) {
    state->count = 0;
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_BRACKET]       = ACTION_TAP_DANCE_DOUBLE(S(KC_9), S(KC_COMM)),
    [TD_CURLY]         = ACTION_TAP_DANCE_DOUBLE(S(KC_LBRC), KC_LBRC),
    [TD_CLOSE_BRACKET] = ACTION_TAP_DANCE_DOUBLE(S(KC_0), S(KC_DOT)),
    [TD_CLOSE_CURLY]   = ACTION_TAP_DANCE_DOUBLE(S(KC_RBRC), KC_RBRC),
    [TD_QUOTDOUBLE]    = ACTION_TAP_DANCE_DOUBLE(KC_QUOT, KC_DQUO),
    [TD_HYPHEN]        = ACTION_TAP_DANCE_FN_ADVANCED(NULL, td_hyphen_finished, td_hyphen_reset),
    [TD_BACKSLASH]     = ACTION_TAP_DANCE_DOUBLE(KC_SLSH, KC_BSLS),
    [TD_ESC_CAPS]      = ACTION_TAP_DANCE_DOUBLE(KC_ESC, KC_CAPS),
    [TD_AT_SHARP]      = ACTION_TAP_DANCE_DOUBLE(S(KC_2), S(KC_3)),
    [TD_HASH]          = ACTION_TAP_DANCE_DOUBLE(KC_NUBS, S(KC_GRV)),
    [TD_TAB]           = ACTION_TAP_DANCE_DOUBLE(KC_TAB, S(KC_TAB)),
    [TD_HEN]           = ACTION_TAP_DANCE_DOUBLE(KC_LNG2, KC_LNG1),
};
