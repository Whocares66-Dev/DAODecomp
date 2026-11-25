#pragma once
// sizeof 0x40 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class FeslText {
public:

    char buf[64];  // +0x0
};
typedef char FeslText_off_buf[offsetof(FeslText, buf) == 0x0 ? 1 : -1];
typedef char FeslText_size[sizeof(FeslText) == 0x40 ? 1 : -1];
