#include "CCCreature.h"
#include "CCCreatureStats.h"

// FUNCTION: 0x006A8A40
void CCCreature::RemoveAbility(int abilityId, ECBase::ECString* tag, unsigned char flag)
{
    int mode = flag ? 2 : 3;
    stats.Get()->RemoveAbility(abilityId, 4, tag, mode);
}