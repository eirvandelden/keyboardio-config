#include <algorithm>
#include <iterator>
#include <vector>

#include "keyboard_report_util.hpp"
#include "keycode.h"
#include "keymap_extras/keymap_dvorak.h"
#include "test_common.hpp"
#include "test_fixture.hpp"
#include "test_keymap_key.hpp"

extern "C" {
#include "macros.h"
#include "tap_hold.h"
}

using testing::_;
using testing::AnyNumber;
using testing::Invoke;

// Records what the host receives: every key as it first appears in a report,
// and every modifier byte that went out.
class TapHold : public TestFixture {
 protected:
  void record_reports(TestDriver& driver) {
    EXPECT_CALL(driver, send_keyboard_mock(_)).Times(AnyNumber()).WillRepeatedly(Invoke([this](report_keyboard_t& report) {
      mods_seen.push_back(report.mods);
      for (uint8_t key : report.keys) {
        if (key != KC_NO && !was_down(key)) {
          typed.push_back(key);
          typed_mods.push_back(report.mods);
        }
      }
      down.assign(std::begin(report.keys), std::end(report.keys));
    }));
  }

  uint8_t all_mods() const {
    uint8_t mods = 0;
    for (uint8_t seen : mods_seen) {
      mods |= seen;
    }
    return mods;
  }

  // The keys currently down in the last report.
  std::vector<uint8_t> keys_down() const {
    std::vector<uint8_t> result;
    std::copy_if(down.begin(), down.end(), std::back_inserter(result), [](uint8_t key) { return key != KC_NO; });
    return result;
  }

  // Mods that went out, other than the Shift that `(` carries.
  uint8_t non_shift_mods() const {
    return all_mods() & ~(MOD_BIT(KC_LSFT) | MOD_BIT(KC_RSFT));
  }

  struct Step {
    KeymapKey* key;
    bool pressed;
    uint16_t wait_ms;
  };

  // Presses and releases keys in order, waiting after each step, then lets
  // every timer run out.
  void play(const std::vector<Step>& steps) {
    idle_for(1000);
    for (const Step& step : steps) {
      step.pressed ? step.key->press() : step.key->release();
      run_one_scan_loop();
      idle_for(step.wait_ms);
    }
    idle_for(400);
  }

  std::vector<uint8_t> typed;
  std::vector<uint8_t> typed_mods;
  std::vector<uint8_t> mods_seen;

 private:
  bool was_down(uint8_t key) const {
    return std::find(down.begin(), down.end(), key) != down.end();
  }

  std::vector<uint8_t> down;
};

// Shorthand for the steps of play().
#define PRESS(key, wait) \
  TapHold::Step { &key, true, wait }
#define RELEASE(key, wait) \
  TapHold::Step { &key, false, wait }

// Matrix halves as tap_hold.c reads them: rows 0-1 are the left hand and
// rows 2-3 the right hand. KeymapKey takes layer, column, row, keycode.
TEST_F(TapHold, ClaudeRollAfterPauseTypesLetters) {
  TestDriver driver;
  auto key_c = KeymapKey(0, 0, 2, LGUI_T(DV_C));
  auto key_l = KeymapKey(0, 1, 2, LCTL_T(DV_L));
  auto key_a = KeymapKey(0, 0, 0, DV_A);
  auto key_u = KeymapKey(0, 1, 0, DV_U);
  set_keymap({key_c, key_l, key_a, key_u});
  record_reports(driver);

  idle_for(1000);
  for (KeymapKey* key : {&key_c, &key_l, &key_a, &key_u}) {
    key->press();
    run_one_scan_loop();
    idle_for(20);
  }
  for (KeymapKey* key : {&key_a, &key_u, &key_c, &key_l}) {
    key->release();
    run_one_scan_loop();
    idle_for(20);
  }
  idle_for(300);

  EXPECT_EQ(all_mods(), 0);
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_I, KC_P, KC_A, KC_F}));
}

TEST_F(TapHold, ClaudeRollSlowSecondKeyTypesLetters) {
  TestDriver driver;
  auto key_c = KeymapKey(0, 0, 2, LGUI_T(DV_C));
  auto key_l = KeymapKey(0, 1, 2, LCTL_T(DV_L));
  auto key_a = KeymapKey(0, 0, 0, DV_A);
  set_keymap({key_c, key_l, key_a});
  record_reports(driver);

  idle_for(1000);
  key_c.press();
  run_one_scan_loop();
  idle_for(160);
  key_l.press();
  run_one_scan_loop();
  idle_for(10);
  key_a.press();
  run_one_scan_loop();
  idle_for(5);
  key_a.release();
  run_one_scan_loop();
  idle_for(5);
  key_c.release();
  run_one_scan_loop();
  key_l.release();
  run_one_scan_loop();
  idle_for(300);

  EXPECT_EQ(all_mods(), 0);
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_I, KC_P, KC_A}));
}

TEST_F(TapHold, CmdChordSendsLeftGui) {
  TestDriver driver;
  auto key_c = KeymapKey(0, 0, 2, LGUI_T(DV_C));
  auto key_a = KeymapKey(0, 0, 0, DV_A);
  set_keymap({key_c, key_a});
  record_reports(driver);

  idle_for(1000);
  key_c.press();
  run_one_scan_loop();
  idle_for(20);
  key_a.press();
  run_one_scan_loop();
  idle_for(20);
  key_a.release();
  run_one_scan_loop();
  idle_for(20);
  key_c.release();
  run_one_scan_loop();
  idle_for(300);

  EXPECT_EQ(all_mods(), MOD_BIT(KC_LGUI));
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_A}));
}

TEST_F(TapHold, CtrlChordSendsLeftCtrl) {
  TestDriver driver;
  auto key_l = KeymapKey(0, 1, 2, LCTL_T(DV_L));
  auto key_a = KeymapKey(0, 0, 0, DV_A);
  set_keymap({key_l, key_a});
  record_reports(driver);

  idle_for(1000);
  key_l.press();
  run_one_scan_loop();
  idle_for(20);
  key_a.press();
  run_one_scan_loop();
  idle_for(20);
  key_a.release();
  run_one_scan_loop();
  idle_for(20);
  key_l.release();
  run_one_scan_loop();
  idle_for(300);

  EXPECT_EQ(all_mods(), MOD_BIT(KC_LCTL));
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_A}));
}

TEST_F(TapHold, HeldLayerKeyThenModTapStillChords) {
  TestDriver driver;
  auto layer_key = KeymapKey(0, 4, 3, MO(1));
  auto key_c = KeymapKey(0, 0, 2, LGUI_T(DV_C));
  auto key_c_up = KeymapKey(1, 0, 2, KC_TRNS);
  auto key_a = KeymapKey(0, 0, 0, DV_A);
  auto key_a_up = KeymapKey(1, 0, 0, KC_B);
  set_keymap({layer_key, key_c, key_c_up, key_a, key_a_up});
  record_reports(driver);

  idle_for(1000);
  layer_key.press();
  run_one_scan_loop();
  idle_for(10);
  key_c.press();
  run_one_scan_loop();
  idle_for(10);
  key_a.press();
  run_one_scan_loop();
  idle_for(10);
  key_a.release();
  run_one_scan_loop();
  idle_for(10);
  key_c.release();
  run_one_scan_loop();
  layer_key.release();
  run_one_scan_loop();
  idle_for(300);

  EXPECT_EQ(all_mods(), MOD_BIT(KC_LGUI));
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_B}));
}

TEST_F(TapHold, PlainKeyThenModTapIsNotARoll) {
  TestDriver driver;
  auto key_h = KeymapKey(0, 2, 2, DV_H);
  auto key_c = KeymapKey(0, 0, 2, LGUI_T(DV_C));
  auto key_a = KeymapKey(0, 0, 0, DV_A);
  set_keymap({key_h, key_c, key_a});
  record_reports(driver);

  idle_for(1000);
  key_h.press();
  run_one_scan_loop();
  idle_for(FLOW_TAP_TERM + 10);
  key_c.press();
  run_one_scan_loop();
  idle_for(10);
  key_h.release();
  run_one_scan_loop();
  idle_for(10);
  key_a.press();
  run_one_scan_loop();
  idle_for(10);
  key_a.release();
  run_one_scan_loop();
  idle_for(10);
  key_c.release();
  run_one_scan_loop();
  idle_for(300);

  EXPECT_EQ(all_mods(), MOD_BIT(KC_LGUI));
  EXPECT_EQ(typed, (std::vector<uint8_t>{DV_H, KC_A}));
}

TEST_F(TapHold, SameHandPairSettlesAsTap) {
  TestDriver driver;
  auto key_c = KeymapKey(0, 0, 2, LGUI_T(DV_C));
  auto key_h = KeymapKey(0, 2, 2, DV_H);
  set_keymap({key_c, key_h});
  record_reports(driver);

  idle_for(1000);
  key_c.press();
  run_one_scan_loop();
  idle_for(20);
  key_h.press();
  run_one_scan_loop();
  idle_for(20);
  key_h.release();
  run_one_scan_loop();
  key_c.release();
  run_one_scan_loop();
  idle_for(300);

  EXPECT_EQ(all_mods(), 0);
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_I, DV_H}));
}

TEST_F(TapHold, SameHandModsHeldPastTappingTermStillChord) {
  TestDriver driver;
  auto key_c = KeymapKey(0, 0, 2, LGUI_T(DV_C));
  auto key_l = KeymapKey(0, 1, 2, LCTL_T(DV_L));
  auto key_a = KeymapKey(0, 0, 0, DV_A);
  set_keymap({key_c, key_l, key_a});
  record_reports(driver);

  idle_for(1000);
  key_c.press();
  run_one_scan_loop();
  idle_for(20);
  key_l.press();
  run_one_scan_loop();
  idle_for(250);
  key_a.press();
  run_one_scan_loop();
  idle_for(20);
  key_a.release();
  run_one_scan_loop();
  idle_for(20);
  key_l.release();
  run_one_scan_loop();
  key_c.release();
  run_one_scan_loop();
  idle_for(300);

  EXPECT_EQ(all_mods(), MOD_BIT(KC_LGUI) | MOD_BIT(KC_LCTL));
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_A}));
}

TEST_F(TapHold, ShiftAfterLetterStillShifts) {
  TestDriver driver;
  auto key_a = KeymapKey(0, 0, 0, DV_A);
  auto key_p = KeymapKey(0, 3, 0, LSFT_T(DV_P));
  auto key_slash = KeymapKey(0, 3, 2, DV_SLSH);
  set_keymap({key_a, key_p, key_slash});
  record_reports(driver);

  idle_for(1000);
  key_a.press();
  run_one_scan_loop();
  idle_for(5);
  key_a.release();
  run_one_scan_loop();
  idle_for(SHIFT_FLOW_TAP_TERM + 20);
  key_p.press();
  run_one_scan_loop();
  idle_for(20);
  key_slash.press();
  run_one_scan_loop();
  idle_for(20);
  key_slash.release();
  run_one_scan_loop();
  idle_for(20);
  key_p.release();
  run_one_scan_loop();
  idle_for(300);

  EXPECT_EQ(all_mods(), MOD_BIT(KC_LSFT));
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_A, DV_SLSH}));
}

TEST_F(TapHold, ModTapMidWordSettlesAsTap) {
  TestDriver driver;
  auto key_a = KeymapKey(0, 0, 0, DV_A);
  auto key_u = KeymapKey(0, 1, 0, DV_U);
  auto key_c = KeymapKey(0, 0, 2, LGUI_T(DV_C));
  set_keymap({key_a, key_u, key_c});
  record_reports(driver);

  idle_for(1000);
  key_a.press();
  run_one_scan_loop();
  idle_for(5);
  key_a.release();
  run_one_scan_loop();
  idle_for(20);
  key_c.press();
  run_one_scan_loop();
  idle_for(20);
  key_u.press();
  run_one_scan_loop();
  idle_for(20);
  key_u.release();
  run_one_scan_loop();
  key_c.release();
  run_one_scan_loop();
  idle_for(300);

  EXPECT_EQ(all_mods(), 0);
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_A, KC_I, KC_F}));
}

// Encoder turns and DIP switches arrive as key events at virtual locations
// past the matrix (rows 250-253). The tracker ignores them, so one arriving
// inside the `c` then `l` roll neither breaks the roll nor touches memory
// outside its per-row table.
TEST_F(TapHold, EventOutsideMatrixDoesNotBreakRoll) {
  TestDriver driver;
  auto key_c = KeymapKey(0, 0, 2, LGUI_T(DV_C));
  auto key_l = KeymapKey(0, 1, 2, LCTL_T(DV_L));
  auto key_a = KeymapKey(0, 0, 0, DV_A);
  auto key_u = KeymapKey(0, 1, 0, DV_U);
  set_keymap({key_c, key_l, key_a, key_u});
  record_reports(driver);

  idle_for(1000);
  key_c.press();
  run_one_scan_loop();
  keyrecord_t encoder = {.event = MAKE_KEYEVENT(KEYLOC_ENCODER_CW, 0, true)};
  tap_hold_track_event(KC_VOLU, &encoder);
  encoder.event.pressed = false;
  tap_hold_track_event(KC_VOLU, &encoder);
  idle_for(20);
  for (KeymapKey* key : {&key_l, &key_a, &key_u}) {
    key->press();
    run_one_scan_loop();
    idle_for(20);
  }
  for (KeymapKey* key : {&key_a, &key_u, &key_c, &key_l}) {
    key->release();
    run_one_scan_loop();
    idle_for(20);
  }
  idle_for(300);

  EXPECT_EQ(all_mods(), 0);
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_I, KC_P, KC_A, KC_F}));
}

// --- F13 keys, Flow Tap, home-row mods --------------------------------------
// Left hand rows 0-1, right hand rows 2-3. Plain keys use QMK keycodes whose
// typed value is the same keycode; mod-taps use the layout's DV_ names.

TEST_F(TapHold, F13KeyTapTypesLeftParen) {
  TestDriver driver;
  auto key_paren = KeymapKey(0, 0, 0, LPRN_F13);
  set_keymap({key_paren});
  record_reports(driver);

  play({PRESS(key_paren, 50), RELEASE(key_paren, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_9}));
  EXPECT_EQ(typed_mods, (std::vector<uint8_t>{MOD_BIT(KC_LSFT)}));
}

TEST_F(TapHold, F13KeyTapTypesMinus) {
  TestDriver driver;
  auto key_minus = KeymapKey(0, 0, 2, MINS_F13);
  set_keymap({key_minus});
  record_reports(driver);

  play({PRESS(key_minus, 50), RELEASE(key_minus, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_QUOT}));
  EXPECT_EQ(all_mods(), 0);
}

TEST_F(TapHold, F13KeyHeldAloneSendsF13) {
  TestDriver driver;
  auto key_paren = KeymapKey(0, 0, 0, LPRN_F13);
  set_keymap({key_paren});
  record_reports(driver);

  play({PRESS(key_paren, 600)});
  EXPECT_EQ(keys_down(), (std::vector<uint8_t>{KC_F13}));
  play({RELEASE(key_paren, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_F13}));
  EXPECT_TRUE(keys_down().empty());
  EXPECT_EQ(all_mods(), 0);
}

TEST_F(TapHold, F13KeyWithOppositeHandKeySendsF13Chord) {
  TestDriver driver;
  auto key_paren = KeymapKey(0, 0, 0, LPRN_F13);
  auto key_space = KeymapKey(0, 5, 3, KC_SPC);
  set_keymap({key_paren, key_space});
  record_reports(driver);

  play({PRESS(key_paren, 20), PRESS(key_space, 20), RELEASE(key_space, 20), RELEASE(key_paren, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_F13, KC_SPC}));
  EXPECT_EQ(all_mods(), 0);
}

TEST_F(TapHold, F13KeyWithSameHandKeyTypesParen) {
  TestDriver driver;
  auto key_paren = KeymapKey(0, 0, 0, LPRN_F13);
  auto key_space = KeymapKey(0, 5, 1, KC_SPC);
  set_keymap({key_paren, key_space});
  record_reports(driver);

  play({PRESS(key_paren, 20), PRESS(key_space, 20), RELEASE(key_space, 20), RELEASE(key_paren, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_9, KC_SPC}));
}

TEST_F(TapHold, F13KeyWithSameHandKeyTypesMinus) {
  TestDriver driver;
  auto key_minus = KeymapKey(0, 0, 2, MINS_F13);
  auto key_space = KeymapKey(0, 5, 3, KC_SPC);
  set_keymap({key_minus, key_space});
  record_reports(driver);

  play({PRESS(key_minus, 20), PRESS(key_space, 20), RELEASE(key_space, 20), RELEASE(key_minus, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_QUOT, KC_SPC}));
  EXPECT_EQ(all_mods(), 0);
}

// `well-known`: `l` (right hand), `-` (right hand F13 key), `k` (left hand).
TEST_F(TapHold, WellKnownFastNeverSendsF13) {
  TestDriver driver;
  auto key_l = KeymapKey(0, 3, 2, KC_L);
  auto key_minus = KeymapKey(0, 0, 3, MINS_F13);
  auto key_k = KeymapKey(0, 3, 0, KC_K);
  set_keymap({key_l, key_minus, key_k});
  record_reports(driver);

  play({PRESS(key_l, 40), PRESS(key_minus, 40), RELEASE(key_l, 30), PRESS(key_k, 30), RELEASE(key_minus, 20), RELEASE(key_k, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_L, KC_QUOT, KC_K}));
  EXPECT_EQ(all_mods(), 0);
}

// `foo(bar)`: `o` and `(` on the left hand, `b` on the right.
TEST_F(TapHold, FooParenBarFastNeverSendsF13) {
  TestDriver driver;
  auto key_o = KeymapKey(0, 5, 0, KC_O);
  auto key_paren = KeymapKey(0, 0, 0, LPRN_F13);
  auto key_b = KeymapKey(0, 5, 2, KC_B);
  set_keymap({key_o, key_paren, key_b});
  record_reports(driver);

  play({PRESS(key_o, 40), RELEASE(key_o, 30), PRESS(key_paren, 40), PRESS(key_b, 40), RELEASE(key_paren, 20), RELEASE(key_b, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_O, KC_9, KC_B}));
  EXPECT_EQ(non_shift_mods(), 0);
}

TEST_F(TapHold, ParenRollAfterPauseNeverSendsF13) {
  TestDriver driver;
  auto key_paren = KeymapKey(0, 0, 0, LPRN_F13);
  auto key_b = KeymapKey(0, 5, 2, KC_B);
  set_keymap({key_paren, key_b});
  record_reports(driver);

  play({PRESS(key_paren, 30), PRESS(key_b, 30), RELEASE(key_paren, 30), RELEASE(key_b, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_9, KC_B}));
  EXPECT_EQ(non_shift_mods(), 0);
}

// `the`: `t` and `h` on the right hand, `e` on the left.
TEST_F(TapHold, TheRollAfterPauseTypesLetters) {
  TestDriver driver;
  auto key_t = KeymapKey(0, 3, 2, LGUI_T(DV_T));
  auto key_h = KeymapKey(0, 4, 2, LSFT_T(DV_H));
  auto key_e = KeymapKey(0, 3, 0, LGUI_T(DV_E));
  set_keymap({key_t, key_h, key_e});
  record_reports(driver);

  play({PRESS(key_t, 40), PRESS(key_h, 40), RELEASE(key_t, 30), PRESS(key_e, 30), RELEASE(key_h, 30), RELEASE(key_e, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{DV_T, DV_H, DV_E}));
  EXPECT_EQ(all_mods(), 0);
}

TEST_F(TapHold, TheAfterSpaceTypesLetters) {
  TestDriver driver;
  auto key_space = KeymapKey(0, 5, 3, KC_SPC);
  auto key_t = KeymapKey(0, 3, 2, LGUI_T(DV_T));
  auto key_h = KeymapKey(0, 4, 2, LSFT_T(DV_H));
  auto key_e = KeymapKey(0, 3, 0, LGUI_T(DV_E));
  set_keymap({key_space, key_t, key_h, key_e});
  record_reports(driver);

  play({PRESS(key_space, 30), RELEASE(key_space, 40), PRESS(key_t, 60), RELEASE(key_t, 20), PRESS(key_h, 40), RELEASE(key_h, 20),
        PRESS(key_e, 50), RELEASE(key_e, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_SPC, DV_T, DV_H, DV_E}));
  EXPECT_EQ(all_mods(), 0);
}

// `on`: `o` (left, Alt) then `n` (right, Alt), a roll between the hands.
TEST_F(TapHold, OnRollTypesLetters) {
  TestDriver driver;
  auto key_o = KeymapKey(0, 5, 0, LALT_T(DV_O));
  auto key_n = KeymapKey(0, 2, 2, LALT_T(DV_N));
  set_keymap({key_o, key_n});
  record_reports(driver);

  play({PRESS(key_o, 40), PRESS(key_n, 40), RELEASE(key_o, 40), RELEASE(key_n, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{DV_O, DV_N}));
  EXPECT_EQ(all_mods(), 0);
}

TEST_F(TapHold, SameHandHomeRowPairsTypeLetters) {
  TestDriver driver;
  auto key_t = KeymapKey(0, 3, 2, LGUI_T(DV_T));
  auto key_n = KeymapKey(0, 2, 2, LALT_T(DV_N));
  auto key_s = KeymapKey(0, 1, 2, LCTL_T(DV_S));
  set_keymap({key_t, key_n, key_s});
  record_reports(driver);

  play({PRESS(key_n, 40), PRESS(key_t, 40), RELEASE(key_n, 30), RELEASE(key_t, 500), PRESS(key_s, 40), PRESS(key_t, 40),
        RELEASE(key_s, 30), RELEASE(key_t, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{DV_N, DV_T, DV_S, DV_T}));
  EXPECT_EQ(all_mods(), 0);
}

// `sh` rolled on the right hand with a left-hand key nested inside the roll.
TEST_F(TapHold, ShRollWithNestedLeftKeyTypesLetters) {
  TestDriver driver;
  auto key_s = KeymapKey(0, 1, 2, LCTL_T(DV_S));
  auto key_h = KeymapKey(0, 4, 2, LSFT_T(DV_H));
  auto key_x = KeymapKey(0, 3, 0, KC_X);
  set_keymap({key_s, key_h, key_x});
  record_reports(driver);

  play({PRESS(key_s, 30), PRESS(key_h, 30), PRESS(key_x, 20), RELEASE(key_x, 20), RELEASE(key_s, 20), RELEASE(key_h, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{DV_S, DV_H, KC_X}));
  EXPECT_EQ(all_mods(), 0);
}

TEST_F(TapHold, HomeRowCtrlChordSendsCtrl) {
  TestDriver driver;
  auto key_a = KeymapKey(0, 6, 0, LCTL_T(DV_A));
  auto key_d = KeymapKey(0, 5, 2, KC_D);
  set_keymap({key_a, key_d});
  record_reports(driver);

  play({PRESS(key_a, 20), PRESS(key_d, 20), RELEASE(key_d, 20), RELEASE(key_a, 0)});

  EXPECT_EQ(all_mods(), MOD_BIT(KC_LCTL));
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_D}));
}

TEST_F(TapHold, HomeRowShiftInsideShiftWindowTypesLetter) {
  TestDriver driver;
  auto key_x = KeymapKey(0, 3, 0, KC_X);
  auto key_u = KeymapKey(0, 4, 1, LSFT_T(DV_U));
  auto key_e = KeymapKey(0, 3, 2, KC_E);
  set_keymap({key_x, key_u, key_e});
  record_reports(driver);

  play({PRESS(key_x, 10), RELEASE(key_x, 40), PRESS(key_u, 20), PRESS(key_e, 20), RELEASE(key_u, 20), RELEASE(key_e, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_X, DV_U, KC_E}));
  EXPECT_EQ(all_mods(), 0);
}

TEST_F(TapHold, HomeRowShiftAfterShiftWindowShifts) {
  TestDriver driver;
  auto key_x = KeymapKey(0, 3, 0, KC_X);
  auto key_u = KeymapKey(0, 4, 1, LSFT_T(DV_U));
  auto key_e = KeymapKey(0, 3, 2, KC_E);
  set_keymap({key_x, key_u, key_e});
  record_reports(driver);

  play({PRESS(key_x, 10), RELEASE(key_x, SHIFT_FLOW_TAP_TERM + 30), PRESS(key_u, 20), PRESS(key_e, 20), RELEASE(key_e, 20),
        RELEASE(key_u, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_X, KC_E}));
  EXPECT_EQ(typed_mods.back(), MOD_BIT(KC_LSFT));
}

// `10-5` with plain digits: `1` (left), `0` (right), `-`, `5`.
TEST_F(TapHold, DigitsAndMinusFastNeverTriggerF13) {
  TestDriver driver;
  auto key_1 = KeymapKey(0, 6, 1, DV_1);
  auto key_0 = KeymapKey(0, 0, 2, DV_0);
  auto key_minus = KeymapKey(0, 0, 3, MINS_F13);
  auto key_5 = KeymapKey(0, 2, 1, KC_5);
  set_keymap({key_1, key_0, key_minus, key_5});
  record_reports(driver);

  play({PRESS(key_1, 40), PRESS(key_0, 30), RELEASE(key_1, 30), PRESS(key_minus, 40), RELEASE(key_0, 20), PRESS(key_5, 30),
        RELEASE(key_minus, 20), RELEASE(key_5, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_1, KC_0, KC_QUOT, KC_5}));
  EXPECT_EQ(all_mods(), 0);
}

// A flow-tapped F13 key or Shift key stays down for a second; the host must
// see one character and no key held down (so no auto-repeat).
TEST_F(TapHold, FlowTappedF13KeySendsOneCharacterWhileHeld) {
  TestDriver driver;
  auto key_l = KeymapKey(0, 3, 2, KC_L);
  auto key_minus = KeymapKey(0, 0, 3, MINS_F13);
  set_keymap({key_l, key_minus});
  record_reports(driver);

  play({PRESS(key_l, 10), RELEASE(key_l, 30), PRESS(key_minus, 1000)});
  EXPECT_TRUE(keys_down().empty());
  play({RELEASE(key_minus, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_L, KC_QUOT}));
}

TEST_F(TapHold, FlowTappedShiftHeldDoesNotRepeat) {
  TestDriver driver;
  auto key_x = KeymapKey(0, 3, 0, KC_X);
  auto key_u = KeymapKey(0, 4, 1, LSFT_T(DV_U));
  set_keymap({key_x, key_u});
  record_reports(driver);

  play({PRESS(key_x, 10), RELEASE(key_x, 30), PRESS(key_u, 1000)});
  EXPECT_TRUE(keys_down().empty());
  play({RELEASE(key_u, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_X, DV_U}));
  EXPECT_EQ(all_mods(), 0);
}

TEST_F(TapHold, ModTapAfterMinusIsFlowTapped) {
  TestDriver driver;
  auto key_minus = KeymapKey(0, 0, 3, MINS_F13);
  auto key_t = KeymapKey(0, 3, 2, LGUI_T(DV_T));
  auto key_e = KeymapKey(0, 3, 0, KC_E);
  set_keymap({key_minus, key_t, key_e});
  record_reports(driver);

  play({PRESS(key_minus, 10), RELEASE(key_minus, 30), PRESS(key_t, 20), PRESS(key_e, 20), RELEASE(key_e, 20), RELEASE(key_t, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_QUOT, DV_T, KC_E}));
  EXPECT_EQ(all_mods(), 0);
}

TEST_F(TapHold, IsFlowTapKeyAcceptsF13KeysDigitsAndLetters) {
  EXPECT_TRUE(is_flow_tap_key(LPRN_F13));
  EXPECT_TRUE(is_flow_tap_key(MINS_F13));
  EXPECT_TRUE(is_flow_tap_key(LCTL_T(DV_1)));
  EXPECT_TRUE(is_flow_tap_key(DV_5));
  EXPECT_TRUE(is_flow_tap_key(LGUI_T(DV_E)));
  EXPECT_TRUE(is_flow_tap_key(KC_SPC));
  EXPECT_FALSE(is_flow_tap_key(KC_ENT));
  EXPECT_FALSE(is_flow_tap_key(F13_SPC));
}

TEST_F(TapHold, GetFlowTapTermGivesShiftItsOwnWindow) {
  keyrecord_t record = {};
  EXPECT_EQ(get_flow_tap_term(LSFT_T(DV_U), &record, KC_A), SHIFT_FLOW_TAP_TERM);
  EXPECT_EQ(get_flow_tap_term(LGUI_T(DV_E), &record, KC_A), FLOW_TAP_TERM);
  EXPECT_EQ(get_flow_tap_term(MINS_F13, &record, KC_A), FLOW_TAP_TERM);
  EXPECT_EQ(get_flow_tap_term(LSFT_T(DV_U), &record, KC_ENT), 0);
  EXPECT_EQ(get_flow_tap_term(LGUI_T(DV_E), &record, F13_SPC), 0);
}

TEST_F(TapHold, ProcessRecordPassesOtherKeysThrough) {
  keyrecord_t record = {.event = MAKE_KEYEVENT(0, 0, true)};
  EXPECT_TRUE(tap_hold_process_record(KC_A, &record));
  EXPECT_TRUE(tap_hold_process_record(LGUI_T(DV_E), &record));
  EXPECT_TRUE(tap_hold_process_record(MO(1), &record));
  EXPECT_TRUE(tap_hold_process_record(KC_F13, &record));
  EXPECT_TRUE(tap_hold_process_record(DV_EXLM, &record));
  EXPECT_TRUE(tap_hold_process_record(DV_1, &record));
  EXPECT_TRUE(tap_hold_process_record(TILD_CTL, &record));  // held: QMK holds Ctrl
  keyrecord_t tapped = {.event = MAKE_KEYEVENT(0, 0, true), .tap = {.count = 1}};
  EXPECT_TRUE(tap_hold_process_record(EQL_CMD, &tapped));  // QMK taps `=` itself
  EXPECT_TRUE(tap_hold_process_record(SLSH_ALT, &tapped));
}

// --- Symbol keys ------------------------------------------------------------

// A mod-tap stores DV_9, so QMK alone would type `9`.
TEST_F(TapHold, ShiftSymbolKeyTapTypesParenNotNine) {
  TestDriver driver;
  auto key_paren = KeymapKey(0, 4, 1, LPRN_SFT);
  set_keymap({key_paren});
  record_reports(driver);

  play({PRESS(key_paren, 50), RELEASE(key_paren, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_9}));
  EXPECT_EQ(typed_mods, (std::vector<uint8_t>{MOD_BIT(KC_LSFT)}));
}

TEST_F(TapHold, SymbolKeysTapTheirSymbols) {
  TestDriver driver;
  auto key_tild = KeymapKey(0, 0, 0, TILD_CTL);
  auto key_plus = KeymapKey(0, 1, 0, PLUS_ALT);
  auto key_ampr = KeymapKey(0, 2, 0, AMPR_CMD);
  auto key_lprn = KeymapKey(0, 3, 0, LPRN_SFT);
  auto key_rprn = KeymapKey(0, 0, 2, RPRN_SFT);
  auto key_eql = KeymapKey(0, 1, 2, EQL_CMD);
  auto key_slsh = KeymapKey(0, 2, 2, SLSH_ALT);
  auto key_astr = KeymapKey(0, 3, 2, ASTR_CTL);
  set_keymap({key_tild, key_plus, key_ampr, key_lprn, key_rprn, key_eql, key_slsh, key_astr});
  record_reports(driver);

  play({PRESS(key_tild, 50), RELEASE(key_tild, 300), PRESS(key_plus, 50), RELEASE(key_plus, 300), PRESS(key_ampr, 50),
        RELEASE(key_ampr, 300), PRESS(key_lprn, 50), RELEASE(key_lprn, 300), PRESS(key_rprn, 50),
        RELEASE(key_rprn, 300), PRESS(key_eql, 50), RELEASE(key_eql, 300), PRESS(key_slsh, 50),
        RELEASE(key_slsh, 300), PRESS(key_astr, 50), RELEASE(key_astr, 0)});

  uint8_t shift = MOD_BIT(KC_LSFT);
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_GRV, KC_RBRC, KC_7, KC_9, KC_0, KC_RBRC, KC_LBRC, KC_8}));
  EXPECT_EQ(typed_mods, (std::vector<uint8_t>{shift, shift, shift, shift, shift, 0, 0, shift}));
}

TEST_F(TapHold, SymbolKeysHoldTheirModifiers) {
  TestDriver driver;
  struct Case {
    uint16_t symbol_key;
    uint8_t mod;
    bool left;
  };
  const Case cases[] = {
      {TILD_CTL, MOD_BIT(KC_LCTL), true},
      {PLUS_ALT, MOD_BIT(KC_LALT), true},
      {AMPR_CMD, MOD_BIT(KC_LGUI), true},
      {LPRN_SFT, MOD_BIT(KC_LSFT), true},
      {RPRN_SFT, MOD_BIT(KC_LSFT), false},
      {EQL_CMD, MOD_BIT(KC_LGUI), false},
      {SLSH_ALT, MOD_BIT(KC_LALT), false},
      {ASTR_CTL, MOD_BIT(KC_LCTL), false},
  };
  for (const Case& each : cases) {
    SCOPED_TRACE(each.symbol_key);
    auto key_symbol = KeymapKey(0, 0, each.left ? 0 : 2, each.symbol_key);
    auto key_other = KeymapKey(0, 5, each.left ? 2 : 0, KC_A);
    set_keymap({key_symbol, key_other});
    record_reports(driver);
    typed.clear();
    mods_seen.clear();

    play({PRESS(key_symbol, 20), PRESS(key_other, 20), RELEASE(key_other, 20), RELEASE(key_symbol, 0)});

    EXPECT_EQ(all_mods(), each.mod);
    EXPECT_EQ(typed, (std::vector<uint8_t>{KC_A}));
  }
}

// `(` then a space on the same hand: Chordal Hold settles the symbol key as a tap.
TEST_F(TapHold, SymbolKeyWithSameHandKeyTypesSymbol) {
  TestDriver driver;
  auto key_paren = KeymapKey(0, 0, 0, LPRN_SFT);
  auto key_space = KeymapKey(0, 5, 1, KC_SPC);
  set_keymap({key_paren, key_space});
  record_reports(driver);

  play({PRESS(key_paren, 20), PRESS(key_space, 20), RELEASE(key_space, 20), RELEASE(key_paren, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_9, KC_SPC}));
  EXPECT_EQ(non_shift_mods(), 0);
}

// `&(` rolled, then a right-hand key nested inside the roll.
TEST_F(TapHold, SymbolRollWithNestedKeyTypesSymbols) {
  TestDriver driver;
  auto key_ampr = KeymapKey(0, 2, 0, AMPR_CMD);
  auto key_paren = KeymapKey(0, 3, 0, LPRN_SFT);
  auto key_x = KeymapKey(0, 3, 2, KC_X);
  set_keymap({key_ampr, key_paren, key_x});
  record_reports(driver);

  play({PRESS(key_ampr, 30), PRESS(key_paren, 30), PRESS(key_x, 20), RELEASE(key_x, 20), RELEASE(key_ampr, 20),
        RELEASE(key_paren, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_7, KC_9, KC_X}));
  EXPECT_EQ(non_shift_mods(), 0);
  EXPECT_EQ(typed_mods.back(), 0);
}

// Accepted Permissive Hold result: after a pause, `(` held while `)` is tapped
// inside it is Shift, so only `)` types.
TEST_F(TapHold, ParenPairOverlapAfterPauseShifts) {
  TestDriver driver;
  auto key_lparen = KeymapKey(0, 0, 0, LPRN_SFT);
  auto key_rparen = KeymapKey(0, 0, 2, RPRN_SFT);
  set_keymap({key_lparen, key_rparen});
  record_reports(driver);

  play({PRESS(key_lparen, 30), PRESS(key_rparen, 30), RELEASE(key_rparen, 30), RELEASE(key_lparen, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_0}));
  EXPECT_EQ(typed_mods, (std::vector<uint8_t>{MOD_BIT(KC_LSFT)}));
}

// A flow-tapped symbol key stays down for a second; the host must see one
// character and no key held down.
TEST_F(TapHold, FlowTappedSymbolKeySendsOneCharacterWhileHeld) {
  TestDriver driver;
  auto key_l = KeymapKey(0, 3, 2, KC_L);
  auto key_ampr = KeymapKey(0, 2, 0, AMPR_CMD);
  set_keymap({key_l, key_ampr});
  record_reports(driver);

  play({PRESS(key_l, 10), RELEASE(key_l, 30), PRESS(key_ampr, 1000)});
  EXPECT_TRUE(keys_down().empty());
  play({RELEASE(key_ampr, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_L, KC_7}));
  EXPECT_EQ(non_shift_mods(), 0);
}

TEST_F(TapHold, SymbolKeyTapThenHoldDoesNotRepeat) {
  TestDriver driver;
  auto key_ampr = KeymapKey(0, 2, 0, AMPR_CMD);
  set_keymap({key_ampr});
  record_reports(driver);

  play({PRESS(key_ampr, 30), RELEASE(key_ampr, 30), PRESS(key_ampr, 1000)});
  EXPECT_TRUE(keys_down().empty());
  play({RELEASE(key_ampr, 0)});

  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_7, KC_7}));
  EXPECT_EQ(non_shift_mods(), 0);
}

// No Retro Tapping: a lone hold settles as Shift, as the base home-row mods do.
TEST_F(TapHold, SymbolKeyHeldAloneTypesNothing) {
  TestDriver driver;
  auto key_paren = KeymapKey(0, 4, 1, LPRN_SFT);
  set_keymap({key_paren});
  record_reports(driver);

  play({PRESS(key_paren, 1000), RELEASE(key_paren, 0)});

  EXPECT_TRUE(typed.empty());
  EXPECT_EQ(all_mods(), MOD_BIT(KC_LSFT));
  EXPECT_TRUE(keys_down().empty());
}

TEST_F(TapHold, FlowTapTermsOfSymbolKeys) {
  keyrecord_t record = {};
  EXPECT_EQ(get_flow_tap_term(LPRN_SFT, &record, KC_A), SHIFT_FLOW_TAP_TERM);
  EXPECT_EQ(get_flow_tap_term(RPRN_SFT, &record, KC_A), SHIFT_FLOW_TAP_TERM);
  EXPECT_EQ(get_flow_tap_term(AMPR_CMD, &record, KC_A), FLOW_TAP_TERM);
  EXPECT_EQ(get_flow_tap_term(ASTR_CTL, &record, KC_A), FLOW_TAP_TERM);
  EXPECT_EQ(get_flow_tap_term(TILD_CTL, &record, KC_A), 0);
  EXPECT_EQ(get_flow_tap_term(PLUS_ALT, &record, KC_A), 0);
  EXPECT_EQ(get_flow_tap_term(EQL_CMD, &record, KC_A), 0);
  EXPECT_EQ(get_flow_tap_term(SLSH_ALT, &record, KC_A), 0);
}

// `(1*2)` typed fast: `(` `1` `2` on the left hand, `*` `)` on the right.
TEST_F(TapHold, SymbolExpressionFastTypesSymbols) {
  TestDriver driver;
  auto key_lparen = KeymapKey(0, 4, 1, LPRN_SFT);
  auto key_1 = KeymapKey(0, 1, 0, KC_1);
  auto key_astr = KeymapKey(0, 2, 2, ASTR_CTL);
  auto key_2 = KeymapKey(0, 2, 0, KC_2);
  auto key_rparen = KeymapKey(0, 1, 2, RPRN_SFT);
  set_keymap({key_lparen, key_1, key_astr, key_2, key_rparen});
  record_reports(driver);

  play({PRESS(key_lparen, 40), PRESS(key_1, 30), RELEASE(key_lparen, 30), PRESS(key_astr, 40), RELEASE(key_1, 20),
        PRESS(key_2, 30), RELEASE(key_astr, 30), PRESS(key_rparen, 40), RELEASE(key_2, 20), RELEASE(key_rparen, 0)});

  uint8_t shift = MOD_BIT(KC_LSFT);
  EXPECT_EQ(typed, (std::vector<uint8_t>{KC_9, KC_1, KC_8, KC_2, KC_0}));
  EXPECT_EQ(typed_mods, (std::vector<uint8_t>{shift, 0, shift, 0, shift}));
}
