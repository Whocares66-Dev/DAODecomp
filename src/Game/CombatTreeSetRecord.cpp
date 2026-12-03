#include "CombatTreeSetRecord.h"
#include "CCCombatData.h"
#include "StringPairEntry.h"

// From src/Game/0x006A4450_CombatTreeSetRecord_CombatTreeSetRecord.cpp
// FUNCTION: 0x006A4450
CombatTreeSetRecord::CombatTreeSetRecord()
{
    weaponSet = CCCombatData::s_weaponSetNone.kind;
    name = CCCombatData::s_weaponSetNone.first;
    desc = CCCombatData::s_weaponSetNone.second;
}
