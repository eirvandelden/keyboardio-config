#pragma once

#include "quantum.h"

#define F13_SPC QK_MACRO_0  // F13+Space key: F13 down, Space tap, F13 up, on press

// Call from process_record_user() before tap_hold_process_record(). Sends a
// macro key's string on press and ignores its release, so it cannot
// auto-repeat. False for a macro key, true for every other key.
bool macros_process_record(uint16_t keycode, keyrecord_t* record);
