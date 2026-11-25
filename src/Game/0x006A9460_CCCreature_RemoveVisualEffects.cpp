// Candidate for 0x006A9460 CCCreature::RemoveVisualEffects. Check: python tools/daocheck.py <this file>

#include "CCObject.h"

#include "CCCreature.h"


// FUNCTION: 0x006A9460
void CCCreature::RemoveVisualEffects()
{
    SetSelectionVfx(0, 0);
    CCObject::RemoveVisualEffects();
}
