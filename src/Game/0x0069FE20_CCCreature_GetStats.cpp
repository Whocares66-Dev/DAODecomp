#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
// Candidate for 0x0069FE20 CCCreature::GetStats.





// FUNCTION: 0x0069FE20
CCCreatureStats* CCCreature::GetStats()
{
    CCCreatureStats* s = stats.Get();
    if (s->creatureAbilities != 0)
    {
        return stats.Get();
    }
    return 0;
}
