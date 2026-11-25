// Candidate for 0x006AAE00 CCCreature::SetCursorTargeted. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCCreature.h"


// FUNCTION: 0x006AAE00
void CCCreature::SetCursorTargeted(bool targeted)
{
    cursorTargeted = targeted;
    UpdateSelectionRing(0);
}
