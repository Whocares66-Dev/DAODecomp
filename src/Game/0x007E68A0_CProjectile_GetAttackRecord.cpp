// Candidate for 0x007E68A0 CProjectile::GetAttackRecord. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "AttackRecordList.h"  // verified class header (tools/adopt.py)


struct CProjectile {
    char pad0[0x488];
    AttackRecordList records;
    void* GetAttackRecord();
};

// FUNCTION: 0x007E68A0
void* CProjectile::GetAttackRecord()
{
    return records.Get(0);
}
