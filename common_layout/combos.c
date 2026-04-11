enum myCombos {
    UJ_ENTER_MAC, UJ_ENTER_WIN,
    JK_Y_MAC, JK_Y_WIN,
    RF_TAB,
    OI_ENTER,
    CDOT_ENTER,
    WE_ESCAPE,
    JM_DELETE_MAC, JM_DELETE_WIN,
    SD_Q,
    KL_P,
    DF_T,
    JK_OSM_MAC, JK_OSM_WIN,
    DF_OSM,

    COMBO_LENGTH,
};
uint16_t COMBO_LEN = COMBO_LENGTH;

const uint16_t PROGMEM uj_mac_combo[]     = {KC_U, SCMDJ_MAC, COMBO_END};
const uint16_t PROGMEM uj_win_combo[]     = {KC_U, SCMDJ_WIN, COMBO_END};
const uint16_t PROGMEM jk_mac_combo[]     = {LOWK, SCMDJ_MAC, COMBO_END};
const uint16_t PROGMEM jk_win_combo[]     = {LOWK, SCMDJ_WIN, COMBO_END};
const uint16_t PROGMEM rf_combo[]         = {KC_R, ARRF, COMBO_END};
const uint16_t PROGMEM oi_combo[]         = {KC_O, KC_I, COMBO_END};
const uint16_t PROGMEM cdot_combo[]       = {KC_COMM, KC_DOT, COMBO_END};
const uint16_t PROGMEM op_combo[]         = {KC_O, KC_P, COMBO_END};
const uint16_t PROGMEM we_combo[]         = {KC_W, KC_E, COMBO_END};
const uint16_t PROGMEM jm_mac_combo[]     = {SCMDJ_MAC, SM, COMBO_END};
const uint16_t PROGMEM jm_win_combo[]     = {SCMDJ_WIN, SM, COMBO_END};
const uint16_t PROGMEM sd_combo[]         = {ALT_S, LOWD, COMBO_END};
const uint16_t PROGMEM kl_combo[]         = {LOWK, ALT_L, COMBO_END};
const uint16_t PROGMEM df_combo[]         = {LOWD, ARRF, COMBO_END};
const uint16_t PROGMEM jk_osm_mac_combo[] = {SCMDJ_MAC, LOWK, COMBO_END};
const uint16_t PROGMEM jk_osm_win_combo[] = {SCMDJ_WIN, LOWK, COMBO_END};
const uint16_t PROGMEM df_osm_combo[]     = {LOWD, ARRF, COMBO_END};

static void process_osm_combo(void) {
    if (is_mac()) {
        set_oneshot_mods(MOD_BIT(KC_LGUI));
    } else {
        set_oneshot_mods(MOD_BIT(KC_LCTL));
    }
}

static void process_we_escape_combo(void) {
    if (get_oneshot_mods() != 0) {
        clear_oneshot_mods();
    } else {
        tap_code(KC_ESC);
    }
}

combo_t key_combos[] = {
    [UJ_ENTER_MAC]  = COMBO(uj_mac_combo, KC_ENT),
    [UJ_ENTER_WIN]  = COMBO(uj_win_combo, KC_ENT),
    [JK_Y_MAC]      = COMBO(jk_mac_combo, KC_Y),
    [JK_Y_WIN]      = COMBO(jk_win_combo, KC_Y),
    [RF_TAB]        = COMBO(rf_combo, KC_TAB),
    [OI_ENTER]      = COMBO(oi_combo, KC_ENT),
    [CDOT_ENTER]    = COMBO(cdot_combo, KC_ENT),
    [WE_ESCAPE]     = COMBO_ACTION(we_combo),
    [JM_DELETE_MAC] = COMBO(jm_mac_combo, KC_DEL),
    [JM_DELETE_WIN] = COMBO(jm_win_combo, KC_DEL),
    [SD_Q]          = COMBO(sd_combo, KC_GRV),
    [KL_P]          = COMBO_ACTION(kl_combo),
    [DF_T]          = COMBO(df_combo, KC_T),
    [JK_OSM_MAC]    = COMBO_ACTION(jk_osm_mac_combo),
    [JK_OSM_WIN]    = COMBO_ACTION(jk_osm_win_combo),
    [DF_OSM]        = COMBO_ACTION(df_osm_combo),
};

void process_combo_event(uint16_t combo_index, bool pressed) {
    switch (combo_index) {
        case JK_OSM_MAC:
        case JK_OSM_WIN:
        case DF_OSM:
            if (pressed) process_osm_combo();
            break;
        case WE_ESCAPE:
            if (pressed) process_we_escape_combo();
            break;
        case KL_P:
            if (pressed) {
                if (is_lin()) {
                    register_code(KC_LGUI);
                    tap_code(KC_SPC);
                    unregister_code(KC_LGUI);
                } else {
                    tap_code(KC_F20);
                }
            }
            break;
    }
}

uint16_t get_combo_term(uint16_t index, combo_t *combo) {
    switch (index) {
        case WE_ESCAPE: return 0;
        case OI_ENTER:  return 1;
    }
    return COMBO_TERM;
}
