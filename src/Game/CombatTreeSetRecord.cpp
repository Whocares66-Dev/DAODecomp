#include "../../include/CombatTreeSetRecord.h"

class CCCombatData {
public:
    static int s_weaponSetNone;
};

extern ECBase::ECString DAT_00C38C08;  // the record's default name and description: string objects
extern ECBase::ECString DAT_00C38C24;

// From src/Game/0x006A4450_CombatTreeSetRecord_CombatTreeSetRecord.cpp
// FUNCTION: 0x006A4450
CombatTreeSetRecord::CombatTreeSetRecord()
{
    weaponSet = CCCombatData::s_weaponSetNone;
    name = DAT_00C38C08;
    desc = DAT_00C38C24;
}
