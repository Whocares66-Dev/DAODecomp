// Candidate for 0x0069EE10 CCCreature::GetControllerHeight.

#include "CCCreature.h"

// FUNCTION: 0x0069EE10
float CCCreature::GetControllerHeight()
{
    float r;
    if (GetHeight(false) < 1.7000000476837158)
    {
        r = GetHeight(false);
    }
    else
    {
        r = 1.7f;
    }
    return r;
}
