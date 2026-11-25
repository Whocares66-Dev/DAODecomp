#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"


// FUNCTION: 0x006A8A70
void CCCreature::AddAbility(int abilityId, void* sourceObject)
{
    int v = ((SmartData::Attribute<int>*)((char*)sourceObject + 4))->Get();
    stats.Get()->AddAbility(abilityId, 4, v);
}
