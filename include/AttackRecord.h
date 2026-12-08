#pragma once
// AttackRecord: one attack result (0xC bytes); offsets and size asserted below.
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class CCObject;

class AttackRecord
{
  public:
    int result;            // +0x0 structs.csv
    unsigned int targetId; // +0x4
    unsigned int effectId; // +0x8 structs.csv
};
