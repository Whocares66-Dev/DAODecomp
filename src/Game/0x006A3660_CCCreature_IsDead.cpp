#include "CCCreature.h"
#include "SmartData/Attribute.h"
// Candidate for 0x006A3660 CCCreature::IsDead.

class CCCreatureStats;




// FUNCTION: 0x006A3660
int CCCreature::IsDead()
{
    if (stats.Get() != 0)
    {
        int health = GetHealth();
        return health <= 0;
    }
    return true;
}
