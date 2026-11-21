#include "../../include/CombatTreeSetRecord.h"

class CCCombatData {
public:
    static int s_weaponSetNone;
};

extern wchar_t DAT_00c38c08[];

extern wchar_t DAT_00c38c24[];

// From src/Game/0x006A4450_CombatTreeSetRecord_CombatTreeSetRecord.cpp
// FUNCTION: 0x006A4450
CombatTreeSetRecord::CombatTreeSetRecord()
{
    weaponSet = CCCombatData::s_weaponSetNone;
    name = DAT_00c38c08;
    desc = DAT_00c38c24;
}
