#include "CCCreature.h"
#include "CAppearance.h"

// FUNCTION: 0x006A21A0
float CCCreature::PersonalSpace()
{
    if (appearance != 0)
        return appearance->radius;
    return 0.0f;
}