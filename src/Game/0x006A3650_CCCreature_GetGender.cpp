// Candidate for 0x006A3650 CCCreature::GetGender. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CAppearance.h"


class CCCreature {
public:
    int pad0[0x7B0 / 4]; // 0x000 - 0x7AF
    CAppearance* appearance; // 0x7B0
    unsigned char GetGender();
};

// FUNCTION: 0x006A3650
unsigned char CCCreature::GetGender()
{
    return appearance->gender;
}
