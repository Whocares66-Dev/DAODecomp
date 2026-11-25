// Candidate for 0x006A0590 CCCreature::GetSurfaceSoundRow. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCCreature.h"


// FUNCTION: 0x006A0590
unsigned int CCCreature::GetSurfaceSoundRow()
{
    return surfaceSoundRow & 0xf;
}
