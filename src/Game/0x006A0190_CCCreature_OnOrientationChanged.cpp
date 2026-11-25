// Candidate for 0x006A0190 CCCreature::OnOrientationChanged. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCObject.h"

#include "CCCreature.h"


// FUNCTION: 0x006A0190
void CCCreature::OnOrientationChanged()
{
    CCObject::OnOrientationChanged();
    MarkPlacementDirty(false);
}
