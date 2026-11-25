#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"

#include "Stub.h"

#include "CAppearance.h"



// FUNCTION: 0x006A7D50
void CCCreature::SetRacialType(int race)
{
    if (stats.Get() != 0)
    {
        stats.Get()->SetRacialType(race);
    }
    if (creatureAppearance != 0)
    {
        ((Stub*)creatureAppearance)->SetDword_0x54(race);
    }
}
