// Candidate for 0x006A0160 CCCreature::GetMainHandAttackRecord. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "AttackRecordList.h"  // verified class header (tools/adopt.py)


class CCCreature {
public:
    int pad0[0xB54 / 4];       // 0x000 - 0xB53
    AttackRecordList attackRecords; // 0xB54
    void* GetMainHandAttackRecord();
};

// FUNCTION: 0x006A0160
void* CCCreature::GetMainHandAttackRecord()
{
    return attackRecords.Get(0);
}
