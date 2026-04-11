static uint16_t last_key_pressed_time = 0;
static uint16_t last_shifted_time     = 0;
static bool     scln_emitted          = false;
static bool     was_shifted           = false;

static bool handle_key_repeat(uint16_t keycode) {
    switch (keycode) {
        case KC_T:  SEND_STRING("ion"); return true;
        case ARRF:  SEND_STRING("un "); return true;
        default:    return false;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        // Replace a quick semicolon with P if typed fast enough
        if (scln_emitted && !was_shifted && record->event.time - last_key_pressed_time < 200) {
            tap_code16(KC_BSPC);
            tap_code16(KC_P);
        }
        scln_emitted = false;
        was_shifted  = false;

        switch (keycode) {
            case SSPACE:
                if (!record->tap.count) {
                    last_shifted_time = record->event.time;
                }
                return true;
            case VRSN:
                SEND_STRING(QMK_KEYBOARD "/" QMK_KEYMAP " @ " QMK_VERSION);
                return false;
            case OS_MAC:
                default_layer_set((layer_state_t)1 << BASE_MAC);
                return false;
            case OS_WIN:
                default_layer_set((layer_state_t)1 << BASE_WIN);
                return false;
            case OS_LIN:
                default_layer_set((layer_state_t)1 << BASE_LIN);
                return false;
            case CMDALTS:
                if (record->tap.count) {
                    leader_start();
                    return false;
                }
                break;
            case C_SCLN:
                if (record->tap.count) {
                    uint16_t last_keycode = get_last_keycode();
                    bool handled = record->event.time - last_key_pressed_time < 200
                                   && handle_key_repeat(last_keycode);
                    if (!handled) {
                        was_shifted  = (get_mods() & MOD_MASK_SHIFT);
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
    }

    last_key_pressed_time = record->event.time;
    return true;
}

void keyboard_post_init_user(void) {
#ifdef RGBLIGHT_COLOR_LAYER_0
    rgblight_setrgb(RGBLIGHT_COLOR_LAYER_0);
#endif
}

bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case CMDBACK:
        case C_A:
        case C_SCLN:
        case ALT_S:
        case LOWTAB:
            return false;
        default:
            return true;
    }
}

void post_process_record_user(uint16_t keycode, keyrecord_t *record) {}

bool process_detected_host_os_user(os_variant_t detected_os) {
    switch (detected_os) {
        case OS_MACOS:
        case OS_IOS:
            default_layer_set((layer_state_t)1 << BASE_MAC);
            break;
        case OS_WINDOWS:
            default_layer_set((layer_state_t)1 << BASE_WIN);
            break;
        case OS_LINUX:
            default_layer_set((layer_state_t)1 << BASE_LIN);
            break;
        case OS_UNSURE:
        default:
            default_layer_set((layer_state_t)1 << BASE_MAC);
            break;
    }
    return true;
}
