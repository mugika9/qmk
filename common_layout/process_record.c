static uint16_t last_key_pressed_time = 0;
static uint16_t last_shifted_time     = 0;
static bool     scln_emitted          = false;
static bool     was_shifted           = false;

// SCMDJ tap-hold state
static uint16_t scmdj_timer        = 0;
static bool     scmdj_is_held      = false;
static bool     scmdj_is_repeating = false;
static bool     scmdj_was_tapped   = false;
static uint16_t scmdj_tap_time     = 0;

static bool handle_key_repeat(uint16_t keycode) {
    switch (keycode) {
        case KC_T:  SEND_STRING("ion"); return true;
        case ARRF:  SEND_STRING("un "); return true;
        default:    return false;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    // Handle SCMDJ - OS-specific tap-hold with key repeat
    if (keycode == SCMDJ) {
        if (record->event.pressed) {
            if (scmdj_was_tapped && timer_elapsed(scmdj_tap_time) < 300) {
                scmdj_is_repeating = true;
                register_code(KC_J);
            } else {
                scmdj_timer        = timer_read();
                scmdj_is_held      = false;
                scmdj_is_repeating = false;
                scmdj_was_tapped   = false;
            }
        } else {
            if (scmdj_is_repeating) {
                unregister_code(KC_J);
                scmdj_is_repeating = false;
                scmdj_was_tapped   = true;
                scmdj_tap_time     = timer_read();
            } else if (scmdj_is_held) {
                unregister_mods(MOD_BIT(KC_LSFT) | MOD_BIT(KC_LGUI) | MOD_BIT(KC_LCTL));
                scmdj_was_tapped = false;
            } else if (timer_elapsed(scmdj_timer) < TAPPING_TERM) {
                tap_code(KC_J);
                scmdj_was_tapped = true;
                scmdj_tap_time   = timer_read();
            }
            scmdj_timer   = 0;
            scmdj_is_held = false;
        }
        return false;
    }

    // Activate SCMDJ hold mode when another key is pressed while it's held
    if (scmdj_timer && !scmdj_is_held && !scmdj_is_repeating && record->event.pressed) {
        scmdj_is_held = true;
        switch (detected_host_os()) {
            case OS_MACOS:
            case OS_IOS:
                register_mods(MOD_BIT(KC_LSFT) | MOD_BIT(KC_LGUI));
                break;
            default:
                register_mods(MOD_BIT(KC_LSFT) | MOD_BIT(KC_LCTL));
                break;
        }
    }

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
