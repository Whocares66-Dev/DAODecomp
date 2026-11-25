// Candidate for 0x006A21A0 CCCreature::PersonalSpace.

#include "CAppearance.h"


class CCCreature {
public:
    int pad0[0x7B0 / 4];
    CAppearance* appearance;   // 0x7B0
    float PersonalSpace();
};

// FUNCTION: 0x006A21A0
float CCCreature::PersonalSpace()
{
    if (appearance != 0)
        return appearance->radius;
    return 0.0f;
}
