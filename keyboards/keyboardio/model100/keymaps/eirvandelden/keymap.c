#include QMK_KEYBOARD_H
#include "keymap_dvorak.h"
#include "macros.h"
#include "tap_hold.h"
#ifdef TYPING_PROFILE
#include "typing_profile.h"
#endif

// BASE is always on. Hold the left palm key for SYMBOLS (the top-right key
// locks it), the right palm key for NAVIGATION, and both for MEDIA.
enum layers { BASE,
              SYMBOLS,
              NAVIGATION,
              MEDIA };

// LAYOUT order, left to right. Row 0 (number row): left outer key, five left,
// five right, right outer key. Rows 1-3: left outer key, five left keys (pinky
// to index stretch), two inner keys, five right keys (index stretch to pinky),
// right outer key. The row 1 inner keys are the LED and Any keys, which sit
// higher on the board. Last row: eight thumb keys, alternating left and right,
// then the left and right palm keys.
// _______ shows the key of the layer below; XXXXXXX sends nothing.
//
// SYMBOLS (the home row holds the base layer's mod under each finger):
//   top     }   1 2 3 4 5   6 7 8 9 0
//   home    %   ~ + & ( !   ? ) = / *   ^
//               Ctl Alt Cmd Sft     Sft Cmd Alt Ctl
//   bottom  ]   ` [ { | #   @ \ } ] $
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYOUT(
    XXXXXXX        , DV_1           , DV_2           , DV_3           , DV_4           , DV_5           , DV_6           , DV_7           , DV_8           , DV_9           , DV_0           , TG(SYMBOLS)    ,
    XXXXXXX        , DV_QUOT        , DV_COMM        , DV_DOT         , DV_P           , DV_Y           , RM_NEXT        , KC_MPRV        , DV_F           , DV_G           , DV_C           , DV_R           , DV_L           , XXXXXXX        ,
    LPRN_F13       , LCTL_T(DV_A)   , LALT_T(DV_O)   , LGUI_T(DV_E)   , LSFT_T(DV_U)   , DV_I           , LGUI(KC_SPC)   , KC_MPLY        , DV_D           , LSFT_T(DV_H)   , LGUI_T(DV_T)   , LALT_T(DV_N)   , LCTL_T(DV_S)   , MINS_F13       ,
    XXXXXXX        , DV_SCLN        , DV_Q           , DV_J           , DV_K           , DV_X           , F13_SPC        , KC_MNXT        , DV_B           , DV_M           , DV_W           , DV_V           , DV_Z           , XXXXXXX        ,
    KC_ESC         , KC_BSPC        , KC_ENT         , KC_SPC         , KC_TAB         , KC_DEL         , KC_LSFT        , KC_RSFT        , MO(SYMBOLS)    , MO(NAVIGATION)
  ), [SYMBOLS] = LAYOUT(
    _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        ,
    DV_RCBR        , DV_1           , DV_2           , DV_3           , DV_4           , DV_5           , _______        , _______        , DV_6           , DV_7           , DV_8           , DV_9           , DV_0           , _______        ,
    DV_PERC        , TILD_CTL       , PLUS_ALT       , AMPR_CMD       , LPRN_SFT       , DV_EXLM        , _______        , _______        , DV_QUES        , RPRN_SFT       , EQL_CMD        , SLSH_ALT       , ASTR_CTL       , DV_CIRC        ,
    DV_RBRC        , DV_GRV         , DV_LBRC        , DV_LCBR        , DV_PIPE        , DV_HASH        , _______        , _______        , DV_AT          , DV_BSLS        , DV_RCBR        , DV_RBRC        , DV_DLR         , _______        ,
    _______        , _______        , _______        , _______        , KC_BSPC        , _______        , _______        , _______        , _______        , MO(MEDIA)
  ), [NAVIGATION] = LAYOUT(
    _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        ,
    _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        ,
    _______        , KC_LCTL        , KC_LALT        , KC_LGUI        , KC_LSFT        , _______        , _______        , _______        , KC_CAPS        , KC_LEFT        , KC_DOWN        , KC_UP          , KC_RGHT        , _______        ,
    _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , KC_INS         , KC_HOME        , KC_PGDN        , KC_PGUP        , KC_END         , _______        ,
    _______        , _______        , _______        , _______        , _______        , _______        , _______        , _______        , MO(MEDIA)      , _______
  ), [MEDIA] = LAYOUT(
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______, _______, _______, _______, RM_PREV, RM_TOGG, RM_TOGG, RM_NEXT, _______,
    _______, KC_LCTL, KC_LALT, KC_LGUI, KC_LSFT, _______, _______, _______, _______, KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT, _______,
    _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, KC_BRID, KC_BRIU, _______, _______,
    _______, KC_MUTE, _______, _______, _______, _______, _______, _______, _______, _______
  ) };

// The time each LED's key was last pressed, for the key-press fade; 0 is never.
// Kept here because QMK's shared hit list drops presses once its oldest is
// about 65 seconds old.
static uint32_t pressed_at[RGB_MATRIX_LED_COUNT];

// Milliseconds since the key at this LED was last pressed, at most KEY_FADE_MS.
// A finished fade forgets its press, so the 32-bit timer wrapping after about
// 49.7 days cannot light a key that was not pressed.
uint16_t key_fade_elapsed(uint8_t led) {
  if (pressed_at[led] == 0) {
    return KEY_FADE_MS;
  }
  uint32_t elapsed = timer_elapsed32(pressed_at[led]);
  if (elapsed >= KEY_FADE_MS) {
    pressed_at[led] = 0;
    return KEY_FADE_MS;
  }
  return elapsed;
}

static void remember_press(keypos_t key) {
  // Sized as QMK's own caller of rgb_matrix_map_row_column_to_led() sizes it.
  uint8_t leds[LED_HITS_TO_REMEMBER];
  uint8_t count = rgb_matrix_map_row_column_to_led(key.row, key.col, leds);
  for (uint8_t i = 0; i < count; i++) {
    pressed_at[leds[i]] = timer_read32() | 1;
  }
}

bool pre_process_record_user(uint16_t keycode, keyrecord_t* record) {
  tap_hold_track_event(keycode, record);
#ifdef TYPING_PROFILE
  typing_profile_log(record);
#endif
  if (record->event.pressed) {
    remember_press(record->event.key);
  }
  return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t* record) {
  return macros_process_record(keycode, record) && tap_hold_process_record(keycode, record);
}

// Start with the lights off on every power-up, as Kaleidoscope returned to its
// default mode, without overwriting the mode the LED key saved.
void keyboard_post_init_user(void) {
  rgb_matrix_mode_noeeprom(RGB_MATRIX_CUSTOM_lights_off);
}
