static void leader_on_windows(void) {
    bool succeed = true;
    if (leader_sequence_one_key(KC_H)) {
        tap_code16(LALT(KC_H));
    } else if (leader_sequence_one_key(KC_J)) {
        tap_code16(LALT(KC_J));
    } else if (leader_sequence_one_key(KC_K)) {
        tap_code16(LALT(KC_K));
    } else if (leader_sequence_one_key(KC_L)) {
        tap_code16(LALT(KC_L));
    } else if (leader_sequence_one_key(KC_D)) {
        set_oneshot_mods(MOD_BIT(KC_LCTL));
    } else if (leader_sequence_one_key(KC_F)) {
        set_oneshot_mods(MOD_BIT(KC_LSFT) | MOD_BIT(KC_LCTL));
    } else if (leader_sequence_one_key(KC_Z)) {
        tap_code16(LCTL(KC_Z));
    } else if (leader_sequence_one_key(KC_X)) {
        tap_code16(LCTL(KC_X));
    } else if (leader_sequence_one_key(KC_C)) {
        tap_code16(LCTL(KC_C));
    } else if (leader_sequence_one_key(KC_V)) {
        tap_code16(LCTL(KC_V));
    } else if (leader_sequence_one_key(KC_DOT)) {
        tap_code16(KC_GRV);
    } else if (leader_sequence_one_key(KC_I)) {
        tap_code16(LCTL(KC_SPC));
    } else if (leader_sequence_two_keys(KC_T, KC_S)) {
        tap_code16(KC_PSCR);
    } else {
        succeed = false;
    }

    if (!succeed) {
        tap_code16(KC_F20);
    }
}

static const uint16_t PROGMEM replay_keys[] = { KC_DOT, KC_O, KC_W, KC_I };
static const int replay_keys_length = sizeof(replay_keys) / sizeof(replay_keys[0]);

static void leader_on_mac(void) {
    bool succeed = true;
    if (leader_sequence_one_key(KC_H)) {
        tap_code16(LSFT(LALT(KC_K)));
    } else if (leader_sequence_one_key(KC_J)) {
        tap_code16(LSFT(LALT(KC_J)));
    } else if (leader_sequence_one_key(KC_K)) {
        tap_code16(LSFT(LALT(KC_K)));
    } else if (leader_sequence_one_key(KC_L)) {
        tap_code16(LSFT(LALT(KC_J)));
    } else if (leader_sequence_one_key(KC_D)) {
        set_oneshot_mods(MOD_BIT(KC_LGUI));
    } else if (leader_sequence_one_key(KC_F)) {
        set_oneshot_mods(MOD_BIT(KC_LSFT) | MOD_BIT(KC_LGUI));
    } else if (leader_sequence_one_key(KC_Z)) {
        tap_code16(LGUI(KC_Z));
    } else if (leader_sequence_one_key(KC_X)) {
        tap_code16(LGUI(KC_X));
    } else if (leader_sequence_one_key(KC_C)) {
        tap_code16(LGUI(KC_C));
    } else if (leader_sequence_one_key(KC_V)) {
        tap_code16(LGUI(KC_V));
    } else if (leader_sequence_one_key(KC_DOT)) {
        tap_code16(KC_GRV);
    } else {
        succeed = false;
        for (int i = 0; i < replay_keys_length; i++) {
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

void leader_start_user(void) {}

void leader_end_user(void) {
    switch (detected_host_os()) {
        case OS_MACOS:
        case OS_IOS:
            leader_on_mac();
            break;
        case OS_WINDOWS:
        case OS_LINUX:
        case OS_UNSURE:
            leader_on_windows();
            break;
    }
}
