// Candidate for 0x006A44D0 CCCreature::IsStealthedHostileTo.

#include "CCCreature.h"


// FUNCTION: 0x006A44D0
int CCCreature::IsStealthedHostileTo(int otherId)
{
    if (stealthMode != 0)
    {
        if (IsHostileTo(otherId) != 0)
        {
            return 1;
        }
    }
    return 0;
}
