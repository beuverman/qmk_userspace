#include QMK_KEYBOARD_H

#define MAGIC_TIMEOUT 3000

enum custom_keycodes {
    USR_NAME = SAFE_RANGE,
};

typedef struct {
    uint16_t keycode;
    uint8_t  mod;
    uint16_t timer;
    bool     active;
    bool     chorded;
} hrm_oneshot_state_t;

static hrm_oneshot_state_t hrm_states[] = {
    { LGUI_T(KC_N), KC_LGUI, 0, false, false },
    { LALT_T(KC_T), KC_LALT, 0, false, false },
    { LCTL_T(KC_R), KC_LCTL, 0, false, false },
    { LSFT_T(KC_D), KC_LSFT, 0, false, false },
    { RSFT_T(KC_S), KC_RSFT, 0, false, false },
    { RCTL_T(KC_A), KC_RCTL, 0, false, false },
    { RALT_T(KC_E), KC_RALT, 0, false, false },
    { RGUI_T(KC_I), KC_RGUI, 0, false, false },
};

static uint16_t magic_timer = 0;


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // Left hand to shortcuts?
    [0] = LAYOUT(
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_BSLS,
        KC_TAB,  KC_X,    KC_K,    KC_L,    KC_C,    KC_P,                         KC_Z,    KC_Y,    KC_O,    KC_H,    KC_SLSH, KC_SCLN,
        SH_OS,   LGUI_T(KC_N),LALT_T(KC_T),LCTL_T(KC_R),LSFT_T(KC_D),LT(1,KC_M),   LT(1,KC_QUOTE),RSFT_T(KC_S),RCTL_T(KC_A),RALT_T(KC_E),RGUI_T(KC_I),KC_MINS,
        KC_LGUI, KC_B,    KC_V,    KC_J,    KC_G,    KC_W,                         KC_Q,    KC_F,    KC_U,    LEADER,  KC_DOT,  CW_TOGG,
                                LT(1,KC_SPACE), LT(3, KC_ENTER),           LT(2, KC_BSPC), QK_AREP
    ),
    [1] = LAYOUT(
        KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                        KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
        _______, KC_GRV,  KC_LABK, KC_RABK, KC_MINS, KC_PIPE,                      KC_QUES, KC_LCBR, KC_RCBR, KC_DLR,  KC_BSLS, KC_F12,
        _______, KC_EXLM, KC_ASTR, KC_SLASH,KC_EQL,  KC_AMPR,                      KC_HASH, KC_LPRN, KC_RPRN, KC_SCLN, KC_UNDS, KC_QUOTE,
        _______, KC_TILD, KC_PLUS, KC_LBRC, KC_RBRC, KC_PERC,                      KC_AT,   KC_COLN, KC_DQUO, KC_COMMA,KC_DOT,  KC_CIRC,
                                                     _______, _______,    _______, _______
    ),
    // rgb controls
    [2] = LAYOUT(
        _______, _______, _______, _______, _______, _______,                      _______, _______, _______, _______, _______, QK_BOOT,
        _______, _______, KC_VOLD, KC_MUTE, KC_VOLU, _______,                      KC_PGUP, KC_HOME, KC_UP,   KC_END,  _______, KC_CAPS,
        _______, USR_NAME,KC_MPRV, KC_MPLY, KC_MNXT, KC_WAKE,                      KC_PGDN, KC_LEFT, KC_DOWN, KC_RGHT, RM_VALU, RM_NEXT,
        _______, _______, KC_BRID, _______, KC_BRIU, KC_SLEP,                      _______, _______, _______, _______, RM_VALD, RM_TOGG,
                                                     _______, _______,    _______, _______
    ),
    [3] = LAYOUT(
        _______, _______, _______, _______, _______, _______,                      _______, _______, _______, _______, _______, _______,
        _______, KC_PSLS, KC_P7,   KC_P8,   KC_P9,   KC_PAST,                      _______, MS_BTN1, MS_UP,   MS_BTN2, _______, _______,
        _______, KC_PMNS, KC_P4,   KC_P5,   KC_P6,   KC_PPLS,                      _______, MS_LEFT, MS_DOWN, MS_RGHT, _______, _______,
        _______, KC_P0,   KC_P1,   KC_P2,   KC_P3,   KC_PERC,                      _______, MS_WHLU, MS_BTN3, MS_WHLD, _______, _______,
                                                     _______, _______,    _______, _______
    ),
    [4] = LAYOUT(
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    _______,
        KC_T,    KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,                         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    _______,
        KC_LCTL, KC_LSFT, KC_A,    KC_S,    KC_D,    KC_F,                         KC_H,    KC_J,    KC_K,    KC_L,    _______, _______,
        KC_B,    KC_G,    KC_Z,    KC_X,    KC_C,    KC_V,                         KC_N,    KC_M,    KC_COMMA,KC_DOT,  _______, _______,
                                                     KC_SPC,  KC_LALT,    _______, _______
    ),
};


uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    // "Timeless" home row mods
    if (record->event.key.row == 2 || record->event.key.row == 8) {
        return TAPPING_TERM + 50;
    }

    return TAPPING_TERM;
}


static hrm_oneshot_state_t *find_hrm_state(uint16_t keycode) {
    for (size_t i = 0; i < ARRAY_SIZE(hrm_states); i++) {
        if (hrm_states[i].keycode == keycode) {
            return &hrm_states[i];
        }
    }
    return NULL;
}


bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        magic_timer = record->event.time;

        // Any other key pressed while a mod-tap key is held counts as a chord
        for (size_t i = 0; i < ARRAY_SIZE(hrm_states); i++) {
            if (hrm_states[i].active) {
                hrm_states[i].chorded = true;
            }
        }
    }

    hrm_oneshot_state_t *state = find_hrm_state(keycode);

    if (state != NULL) {
        if (record->event.pressed) {
            state->timer   = record->event.time;
            state->active  = true;
            state->chorded = false;
        } else {
            bool was_active = state->active;
            bool was_chorded = state->chorded;
            uint16_t elapsed = timer_elapsed(state->timer);
            uint16_t term = GET_TAPPING_TERM(keycode, record);

            state->active  = false;
            state->chorded = false;

            // Only convert to a one-shot mod if held past TAPPING_TERM without chording
            if (was_active && !was_chorded && record->tap.count == 0 && elapsed >= term) {
                unregister_mods(MOD_BIT(state->mod));
                set_oneshot_mods(MOD_BIT(state->mod));
                return false;
            }
        }
        return true;
    }

    switch (keycode) {
        case USR_NAME:
            if (record->event.pressed) {
                SEND_STRING("TheNamel3s5One");
            }
            return false;
    }

    return true;
}

// Using alt repeat key as magic key
// Repeat if no rules match
uint16_t get_alt_repeat_key_keycode_user(uint16_t keycode, uint8_t mods) {
    uint16_t elapsed = timer_elapsed(magic_timer);

    if (elapsed > MAGIC_TIMEOUT) {
        set_oneshot_mods(MOD_BIT(KC_LSFT));
        return KC_NO;
    }

    switch (keycode) {
        // Chog magic rules
        case LT(1,KC_QUOTE): return KC_S;
        case RCTL_T(KC_A): return KC_U;
        case KC_B: return KC_L;
        case KC_G: return KC_L;
        case KC_H: return KC_E;
        case LT(1,KC_M): return KC_P;
        case KC_O: return KC_U;
        case LCTL_T(KC_R): return KC_L;
        case KC_U: return KC_A;
        case KC_W: return KC_L;
        case KC_Y: return KC_S;

        // Additional rules
        case KC_Q: return KC_U;
        case LGUI_T(KC_N): return KC_N;
        case LALT_T(KC_T): return KC_T;
        case LSFT_T(KC_D): return KC_D;
        case RSFT_T(KC_S): return KC_S;
        case RALT_T(KC_E): return KC_E;
        case RGUI_T(KC_I): return KC_I;
        case LT(1, KC_SPACE):
        case LT(3, KC_ENTER):
        case LT(2, KC_BSPC):
        case KC_COMM: // Solely to fix issue with leader key on comma
        case KC_DQUO:
            set_oneshot_mods(MOD_BIT(KC_LSFT));
            return KC_NO;
    }

    return keycode;
}


const uint16_t PROGMEM GAM_TOGG[]  = {KC_V, KC_J, KC_G, COMBO_END};
const uint16_t PROGMEM SC_OSL[]    = {KC_C, KC_P, COMBO_END};
const uint16_t PROGMEM LYR_LCK_L[] = {KC_B, KC_V, COMBO_END};
const uint16_t PROGMEM LYR_LCK_R[] = {KC_COMM, KC_DOT, COMBO_END};
combo_t key_combos[] = {
    COMBO(GAM_TOGG, TG(4)),
    COMBO(SC_OSL, OSL(2)),
    COMBO(LYR_LCK_L, QK_LLCK),
    COMBO(LYR_LCK_R, QK_LLCK),
};


const key_override_t override_1 = ko_make_basic(MOD_MASK_SHIFT, KC_1, KC_1);
const key_override_t override_2 = ko_make_basic(MOD_MASK_SHIFT, KC_2, KC_2);
const key_override_t override_3 = ko_make_basic(MOD_MASK_SHIFT, KC_3, KC_3);
const key_override_t override_4 = ko_make_basic(MOD_MASK_SHIFT, KC_4, KC_4);
const key_override_t override_5 = ko_make_basic(MOD_MASK_SHIFT, KC_5, KC_5);
const key_override_t override_6 = ko_make_basic(MOD_MASK_SHIFT, KC_6, KC_6);
const key_override_t override_7 = ko_make_basic(MOD_MASK_SHIFT, KC_7, KC_7);
const key_override_t override_8 = ko_make_basic(MOD_MASK_SHIFT, KC_8, KC_8);
const key_override_t override_9 = ko_make_basic(MOD_MASK_SHIFT, KC_9, KC_9);
const key_override_t override_0 = ko_make_basic(MOD_MASK_SHIFT, KC_0, KC_0);

// This loses the layer tap functionality in the override
const key_override_t override_bspc = ko_make_basic(MOD_MASK_SHIFT, LT(2, KC_BSPC), KC_DEL);

// This globally defines all key overrides to be used
const key_override_t *key_overrides[] = {
	&override_1,
    &override_2,
    &override_3,
    &override_4,
    &override_5,
    &override_6,
    &override_7,
    &override_8,
    &override_9,
    &override_0,
    &override_bspc
};


const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM =
    LAYOUT(
        '*', 'L', 'L', 'L', 'L', 'L',   'R', 'R', 'R', 'R', 'R', '*', 
        '*', 'L', 'L', 'L', 'L', 'L',   'R', 'R', 'R', 'R', 'R', '*', 
        '*', 'L', 'L', 'L', 'L', 'L',   'R', 'R', 'R', 'R', 'R', '*', 
        '*', 'L', 'L', 'L', 'L', 'L',   'R', 'R', 'R', 'R', 'R', '*', 
                            '*', '*',   '*', '*'
    );