#pragma once
// Some includers still rename the record types around this header.
#pragma push_macro("AttackRecord")
#pragma push_macro("CastRecord")
#undef AttackRecord
#undef CastRecord

// AttackRecordList::Get uses the recovered name for the first word.
#define unk0 result
#include "AttackRecord.h"
#undef unk0
#include "CastRecord.h"
#include <string.h>
#include "FixedArray.h"

class AttackRecordList
{
  public:
    AttackRecordList();
    ~AttackRecordList();
    AttackRecord *Get(unsigned int index);
    CastRecord *GetCastRecord(); // 0x006972A0
    FixedArray<AttackRecord *> hands;
    CastRecord *castRecord;
};

#pragma pop_macro("CastRecord")
#pragma pop_macro("AttackRecord")
