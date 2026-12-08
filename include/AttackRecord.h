#pragma once
// AttackRecord: one attack result (0xC bytes); offsets and size asserted below.
// sizeof 0xC (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

class CCObject;

class AttackRecord
{
  public:
    CCObject *GetTarget(AttackRecord *record); // 0x006A0480

    int result;            // +0x0 structs.csv
    unsigned int targetId; // +0x4
    unsigned int effectId; // +0x8 structs.csv
};
typedef char AttackRecord_off_result[offsetof(AttackRecord, result) == 0x0 ? 1 : -1];
typedef char AttackRecord_off_targetId[offsetof(AttackRecord, targetId) == 0x4 ? 1 : -1];
typedef char AttackRecord_off_effectId[offsetof(AttackRecord, effectId) == 0x8 ? 1 : -1];
typedef char AttackRecord_size[sizeof(AttackRecord) == 0xC ? 1 : -1];
