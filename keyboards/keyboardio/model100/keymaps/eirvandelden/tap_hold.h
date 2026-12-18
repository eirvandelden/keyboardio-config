#pragma once

#include "keymap_extras/keymap_dvorak.h"
#include "quantum.h"

// LT() keeps only the low byte of its tap key, so `(` is stored as DV_9
// and tap_hold_process_record() sends DV_LPRN.
#define LPRN_F13 LT(0, DV_9)     // tap `(`, hold F13
#define MINS_F13 LT(0, DV_MINS)  // tap `-`, hold F13

// Symbol layer home row: the base layer's mod under each finger on hold, the
// symbol in the name on a tap. A mod-tap stores only an unshifted tap key, so
// tap_character() in tap_hold.c sends the shifted symbols; QMK taps = and /
// itself. keymap.c uses these names only, never the raw mod-tap.
#define TILD_CTL LCTL_T(DV_GRV)   // tap `~`, hold Ctrl
#define PLUS_ALT LALT_T(DV_EQL)   // tap `+`, hold Alt
#define AMPR_CMD LGUI_T(DV_7)     // tap `&`, hold Cmd
#define LPRN_SFT LSFT_T(DV_9)     // tap `(`, hold Shift
#define RPRN_SFT LSFT_T(DV_0)     // tap `)`, hold Shift
#define EQL_CMD  LGUI_T(DV_EQL)   // tap `=`, hold Cmd
#define SLSH_ALT LALT_T(DV_SLSH)  // tap `/`, hold Alt
#define ASTR_CTL LCTL_T(DV_8)     // tap `*`, hold Ctrl

// Call for every key event, in press order, from pre_process_record_user().
// Counts mod-taps and layer-taps in a same-hand roll.
void tap_hold_track_event(uint16_t keycode, keyrecord_t* record);

// Call from process_record_user(). A held F13 key registers F13 until release;
// a tapped F13 key, shifted symbol key or Shift mod-tap sends its character
// once and ignores the release, so it cannot auto-repeat. False for those
// keys, true otherwise.
bool tap_hold_process_record(uint16_t keycode, keyrecord_t* record);
