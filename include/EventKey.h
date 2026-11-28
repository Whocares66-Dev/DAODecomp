#pragma once
// sizeof 0x10 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class EventKey
{
  public:
    unsigned flags; // +0x0
    unsigned hash;  // +0x4
    short keyCode;  // +0x8
    char b2;        // +0xA
    char b3;        // +0xB
    int b4;         // +0xC
};
typedef char EventKey_off_flags[offsetof(EventKey, flags) == 0x0 ? 1 : -1];
typedef char EventKey_off_hash[offsetof(EventKey, hash) == 0x4 ? 1 : -1];
typedef char EventKey_off_keyCode[offsetof(EventKey, keyCode) == 0x8 ? 1 : -1];
typedef char EventKey_off_b2[offsetof(EventKey, b2) == 0xA ? 1 : -1];
typedef char EventKey_off_b3[offsetof(EventKey, b3) == 0xB ? 1 : -1];
typedef char EventKey_off_b4[offsetof(EventKey, b4) == 0xC ? 1 : -1];
typedef char EventKey_size[sizeof(EventKey) == 0x10 ? 1 : -1];
