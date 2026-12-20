#include "macros.h"

bool macros_process_record(uint16_t keycode, keyrecord_t* record) {
  if (keycode != F13_SPC) {
    return true;
  }
  if (record->event.pressed) {
    SEND_STRING(SS_DOWN(X_F13) SS_TAP(X_SPC) SS_UP(X_F13));
  }
  return false;
}
