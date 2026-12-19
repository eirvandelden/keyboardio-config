#include "tap_hold.h"

// Rows 0-3 of the matrix are the left half, rows 4-7 the right half.
char chordal_hold_handedness(keypos_t key) {
  return key.row < MATRIX_ROWS / 2 ? 'L' : 'R';
}

static bool is_tap_hold(uint16_t keycode) {
  return IS_QK_MOD_TAP(keycode) || IS_QK_LAYER_TAP(keycode);
}

// Shift right after a letter is ordinary typing (`word?`), so the Shift keys
// get a shorter Flow Tap window than Ctrl, Alt and Cmd.
static bool is_shift_mod_tap(uint16_t keycode) {
  return IS_QK_MOD_TAP(keycode) && (QK_MOD_TAP_GET_MODS(keycode) & MOD_LSFT);
}

// QMK's default set (letters, space, `.`, `,`, `;`, `/`) plus the digits and the
// key that types `-`, which covers the F13 keys' tap keys and the symbol keys
// that store a digit (`&` `(` `)` `*`).
bool is_flow_tap_key(uint16_t keycode) {
  if ((get_mods() & (MOD_MASK_CG | MOD_BIT_LALT)) != 0) {
    return false;  // Hotkeys are not typing.
  }
  switch (get_tap_keycode(keycode)) {
    case KC_SPC:
    case KC_A ... KC_Z:
    case KC_1 ... KC_0:
    case KC_DOT:
    case KC_COMM:
    case KC_SCLN:
    case KC_SLSH:
    case KC_QUOT:
      return true;
  }
  return false;
}

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t* record, uint16_t prev_keycode) {
  if (!is_flow_tap_key(keycode) || !is_flow_tap_key(prev_keycode)) {
    return 0;
  }
  return is_shift_mod_tap(keycode) ? SHIFT_FLOW_TAP_TERM : FLOW_TAP_TERM;
}

// Matrix positions of tap-hold keys that were pressed while another tap-hold key on the
// same hand was still held: a roll such as `c` then `l` in "claude". Both keys
// give up Permissive Hold until their next press, so a key nested inside the
// roll cannot turn both into held modifiers.
static matrix_row_t rolled[MATRIX_ROWS];

static struct {
  keypos_t key;
  bool is_tap_hold;
  bool is_down;
} last_press;

// Encoders and DIP switches send events from virtual rows past the matrix.
static bool in_matrix(keypos_t key) {
  return key.row < MATRIX_ROWS && key.col < MATRIX_COLS;
}

static bool is_rolled(keypos_t key) {
  return in_matrix(key) && (rolled[key.row] & ((matrix_row_t)1 << key.col));
}

static void set_rolled(keypos_t key, bool value) {
  matrix_row_t bit = (matrix_row_t)1 << key.col;
  rolled[key.row] = value ? (rolled[key.row] | bit) : (rolled[key.row] & ~bit);
}

static bool continues_roll(keypos_t key, bool is_tap_hold_key) {
  return is_tap_hold_key && last_press.is_tap_hold && last_press.is_down &&
         chordal_hold_handedness(key) == chordal_hold_handedness(last_press.key);
}

static void track_press(keypos_t key, bool is_tap_hold_key) {
  bool rolling = continues_roll(key, is_tap_hold_key);
  set_rolled(key, rolling);
  if (rolling) {
    set_rolled(last_press.key, true);
  }
  last_press.key = key;
  last_press.is_tap_hold = is_tap_hold_key;
  last_press.is_down = true;
}

void tap_hold_track_event(uint16_t keycode, keyrecord_t* record) {
  keypos_t key = record->event.key;
  if (!in_matrix(key)) {
    return;
  }
  if (record->event.pressed) {
    track_press(key, is_tap_hold(keycode));
  } else if (KEYEQ(key, last_press.key)) {
    last_press.is_down = false;
  }
}

bool get_permissive_hold(uint16_t keycode, keyrecord_t* record) {
  return !is_rolled(record->event.key);
}

// The character a tap of this key types, sent by tap_hold_process_record(), or
// KC_NO when QMK types the tap itself. The one place that says which symbol
// each symbol key types.
static uint16_t tap_character(uint16_t keycode) {
  switch (keycode) {
    case LPRN_F13:
      return DV_LPRN;
    case MINS_F13:
      return DV_MINS;
    case TILD_CTL:
      return DV_TILD;
    case PLUS_ALT:
      return DV_PLUS;
    case AMPR_CMD:
      return DV_AMPR;
    case LPRN_SFT:
      return DV_LPRN;
    case RPRN_SFT:
      return DV_RPRN;
    case ASTR_CTL:
      return DV_ASTR;
  }
  // EQL_CMD and SLSH_ALT store their own symbol: QMK taps them, so they
  // auto-repeat like the base Cmd and Alt letters.
  // A base-layer Shift letter types its own letter.
  return is_shift_mod_tap(keycode) ? QK_MOD_TAP_GET_TAP_KEYCODE(keycode) : KC_NO;
}

static bool is_f13_key(uint16_t keycode) {
  return keycode == LPRN_F13 || keycode == MINS_F13;
}

bool tap_hold_process_record(uint16_t keycode, keyrecord_t* record) {
  uint16_t character = tap_character(keycode);
  if (character == KC_NO) {
    return true;  // QMK handles every other key.
  }
  if (record->tap.count == 0) {
    if (!is_f13_key(keycode)) {
      return true;  // QMK holds the modifier.
    }
    record->event.pressed ? register_code(KC_F13) : unregister_code(KC_F13);
    return false;
  }
  if (record->event.pressed) {
    tap_code16(character);
  }
  return false;
}
