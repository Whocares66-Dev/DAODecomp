#include "CCCreature.h"
#include "CCreatureAttribute.h"

// FUNCTION: 0x00630460
int CCCreature::GetLevel()
{
    return static_cast<int>((*attributes.GetValueAddress())[15]->total.Get());
}
