#include "CCAreaOfEffectObject.h"
// Candidate for 0x007E4A30 CCAreaOfEffectObject::RaiseEnterOrExitEvent. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



// FUNCTION: 0x007E4A30
void CCAreaOfEffectObject::RaiseEnterOrExitEvent(int entering, unsigned int creatorId, unsigned int objectId, unsigned int abilityId, int immediate)
{
    creatorId = this->creatorId;
    abilityId = this->abilityId;
    CCObject::RaiseEnterOrExitEvent((unsigned char)entering, creatorId, objectId, (void*)abilityId, (unsigned char)immediate);
}
