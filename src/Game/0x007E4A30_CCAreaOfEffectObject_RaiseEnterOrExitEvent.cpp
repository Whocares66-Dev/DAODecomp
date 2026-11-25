#include "CCAreaOfEffectObject.h"
// Candidate for 0x007E4A30 CCAreaOfEffectObject::RaiseEnterOrExitEvent. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



// FUNCTION: 0x007E4A30
void CCAreaOfEffectObject::RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void* otherObject, unsigned char runNow)
{
    a = this->creatorId;
    otherObject = (void*)this->abilityId;
    CCObject::RaiseEnterOrExitEvent(enter, a, b, otherObject, runNow);
}
