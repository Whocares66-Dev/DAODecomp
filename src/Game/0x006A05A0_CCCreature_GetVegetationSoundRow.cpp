// Candidate for 0x006A05A0 CCCreature::GetVegetationSoundRow. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCCreature.h"


// FUNCTION: 0x006A05A0
unsigned int CCCreature::GetVegetationSoundRow()
{
    return surfaceSoundRow >> 4;
}
