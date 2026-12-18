#pragma once

#include "quantum.h"

// Prints one line per raw key event: "tp <timer_read32 ms> <matrix row> <matrix col> <d|u>".
void typing_profile_log(keyrecord_t* record);
