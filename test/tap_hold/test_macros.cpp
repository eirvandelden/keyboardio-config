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

using testing::_;  // EXPECT_NO_REPORT expands to a bare `_`.
using testing::InSequence;

// Matrix halves as tap_hold.c reads them: rows 0-1 are the left hand and
// rows 2-3 the right hand. KeymapKey takes layer, column, row, keycode.
class Macros : public TestFixture {
 protected:
  void expect_f13_space(TestDriver& driver) {
    EXPECT_REPORT(driver, (KC_F13));
    EXPECT_REPORT(driver, (KC_F13, KC_SPC));
    EXPECT_REPORT(driver, (KC_F13));
    EXPECT_EMPTY_REPORT(driver);
  }

  void press_or_release(KeymapKey& key, bool pressed) {
    pressed ? key.press() : key.release();
    run_one_scan_loop();
  }
};

TEST_F(Macros, F13SpaceKeySendsF13ThenSpaceOnPress) {
  TestDriver driver;
  auto key = KeymapKey(0, 1, 0, F13_SPC);
  set_keymap({key});

  {
    InSequence seq;
    expect_f13_space(driver);
  }
  press_or_release(key, true);
  testing::Mock::VerifyAndClearExpectations(&driver);

  EXPECT_NO_REPORT(driver);
  press_or_release(key, false);
}

TEST_F(Macros, F13SpaceKeyHeldDoesNotRepeat) {
  TestDriver driver;
  auto key = KeymapKey(0, 1, 0, F13_SPC);
  set_keymap({key});

  {
    InSequence seq;
    expect_f13_space(driver);
  }
  press_or_release(key, true);
  testing::Mock::VerifyAndClearExpectations(&driver);

  EXPECT_NO_REPORT(driver);
  idle_for(1000);
  press_or_release(key, false);
}

TEST_F(Macros, F13SpaceKeyEachPressSendsOnce) {
  TestDriver driver;
  auto key = KeymapKey(0, 1, 0, F13_SPC);
  set_keymap({key});

  {
    InSequence seq;
    expect_f13_space(driver);
    expect_f13_space(driver);
  }
  press_or_release(key, true);
  press_or_release(key, false);
  idle_for(50);
  press_or_release(key, true);
  press_or_release(key, false);
}

TEST_F(Macros, F13SpaceKeyWorksOnUpperLayer) {
  TestDriver driver;
  auto palm = KeymapKey(0, 0, 1, MO(1));
  auto key = KeymapKey(0, 1, 0, F13_SPC);
  auto key_transparent = KeymapKey(1, 1, 0, KC_TRNS);
  set_keymap({palm, key, key_transparent});

  press_or_release(palm, true);
  {
    InSequence seq;
    expect_f13_space(driver);
  }
  press_or_release(key, true);
  testing::Mock::VerifyAndClearExpectations(&driver);

  EXPECT_NO_REPORT(driver);
  press_or_release(key, false);
  press_or_release(palm, false);
}

TEST_F(Macros, F13SpaceKeyWhileF13HeldReleasesF13) {
  TestDriver driver;
  auto key_minus = KeymapKey(0, 0, 2, MINS_F13);
  auto key = KeymapKey(0, 1, 0, F13_SPC);
  set_keymap({key_minus, key});

  EXPECT_REPORT(driver, (KC_F13));
  press_or_release(key_minus, true);
  idle_for(TAPPING_TERM + 50);
  testing::Mock::VerifyAndClearExpectations(&driver);

  // register_code() forces a new press of an F13 that is already down.
  {
    InSequence seq;
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_REPORT(driver, (KC_F13));
    EXPECT_REPORT(driver, (KC_F13, KC_SPC));
    EXPECT_REPORT(driver, (KC_F13));
    EXPECT_EMPTY_REPORT(driver);
  }
  press_or_release(key, true);
  press_or_release(key, false);
  testing::Mock::VerifyAndClearExpectations(&driver);

  EXPECT_NO_REPORT(driver);
  press_or_release(key_minus, false);
}

TEST_F(Macros, F13SpaceKeyWithHeldCmdSendsCmd) {
  TestDriver driver;
  auto key_cmd = KeymapKey(0, 0, 2, LGUI_T(DV_T));
  auto key = KeymapKey(0, 1, 0, F13_SPC);
  set_keymap({key_cmd, key});

  EXPECT_REPORT(driver, (KC_LGUI));
  press_or_release(key_cmd, true);
  idle_for(TAPPING_TERM + 50);
  testing::Mock::VerifyAndClearExpectations(&driver);

  {
    InSequence seq;
    EXPECT_REPORT(driver, (KC_LGUI, KC_F13));
    EXPECT_REPORT(driver, (KC_LGUI, KC_F13, KC_SPC));
    EXPECT_REPORT(driver, (KC_LGUI, KC_F13));
    EXPECT_REPORT(driver, (KC_LGUI));
  }
  press_or_release(key, true);
  press_or_release(key, false);
  testing::Mock::VerifyAndClearExpectations(&driver);

  EXPECT_EMPTY_REPORT(driver);
  press_or_release(key_cmd, false);
}

TEST_F(Macros, MacrosProcessRecordClaimsOnlyF13Space) {
  TestDriver driver;
  keyrecord_t pressed = {.event = MAKE_KEYEVENT(0, 1, true)};
  keyrecord_t released = {.event = MAKE_KEYEVENT(0, 1, false)};

  {
    InSequence seq;
    expect_f13_space(driver);
  }
  EXPECT_FALSE(macros_process_record(F13_SPC, &pressed));
  testing::Mock::VerifyAndClearExpectations(&driver);

  EXPECT_NO_REPORT(driver);
  EXPECT_FALSE(macros_process_record(F13_SPC, &released));
  EXPECT_TRUE(macros_process_record(KC_A, &pressed));
  EXPECT_TRUE(macros_process_record(KC_F13, &pressed));
  EXPECT_TRUE(macros_process_record(LPRN_F13, &pressed));
  EXPECT_TRUE(macros_process_record(MO(1), &pressed));
}
