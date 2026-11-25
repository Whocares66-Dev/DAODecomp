// Candidate for 0x006A0160 CCCreature::GetMainHandAttackRecord. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "AttackRecordList.h"  // verified class header (tools/adopt.py)


#include "CCCreature.h"


// FUNCTION: 0x006A0160
void* CCCreature::GetMainHandAttackRecord()
{
    return attackRecords.Get(0);
}
