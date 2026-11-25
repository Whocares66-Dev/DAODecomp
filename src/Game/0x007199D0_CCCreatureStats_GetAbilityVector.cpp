#include "ECBase/ECDynArray.h"
#include "CCCreatureStats.h"



// FUNCTION: 0x007199D0
void* CCCreatureStats::GetAbilityVector(int abilityType)
{
    unsigned idx = abilityType - 1;
    if (idx < 4) {
        return (char*)this + (idx + 0x15) * 16;
    }
    return &talents;
}
