#include "CombatTreeSetRecord.h"
#include "CCCombatData.h"
#include "StringPairEntry.h"
#include "WeaponSetRecord.h"

// From src/Game/0x006A4450_CombatTreeSetRecord_CombatTreeSetRecord.cpp
// FUNCTION: 0x006A4450
CombatTreeSetRecord::CombatTreeSetRecord()
{
    weaponSet = CCCombatData::s_weaponSetNone.styleId;
    name = CCCombatData::s_weaponSetNone.nameA;
    desc = CCCombatData::s_weaponSetNone.nameB;
}
