// Candidate for 0x006AC230 CCCreature::IsPerceivingHostiles.

#include "CCCreature.h"

// FUNCTION: 0x006AC230
bool CCCreature::IsPerceivingHostiles()
{
    bool found = false;
    DefaultSet<int>::Iterator it;
    int otherId = perceivedIds.Begin(it);
    while (it.second)
    {
        if (IsHostileTo(otherId) == 1)
        {
            found = true;
            break;
        }
        otherId = perceivedIds.Next(it);
    }
    return found;
}
