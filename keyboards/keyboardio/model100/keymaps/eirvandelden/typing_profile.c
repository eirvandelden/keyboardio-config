#include "typing_profile.h"

void typing_profile_log(keyrecord_t* record) {
  uprintf("tp %lu %u %u %c\n", (unsigned long)timer_read32(), record->event.key.row, record->event.key.col,
          record->event.pressed ? 'd' : 'u');
}
