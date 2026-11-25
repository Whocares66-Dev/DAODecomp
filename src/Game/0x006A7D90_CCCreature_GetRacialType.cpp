#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CAppearance.h"

// FUNCTION: 0x006A7D90
int CCCreature::GetRacialType()
{
    if (stats.Get() != 0)
    {
        return stats.Get()->GetRacialType();
    }
    if (appearance != 0)
    {
        return appearance->dw54;
    }
    return -1;
}