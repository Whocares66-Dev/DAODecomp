// Candidate for 0x006A2580 CCCreature::IsInCombat.

class CCCombatData {
public:
    int combatState;
};

#include "CCCreature.h"


// FUNCTION: 0x006A2580
bool CCCreature::IsInCombat()
{
    return combatData->combatState == 1;
}
