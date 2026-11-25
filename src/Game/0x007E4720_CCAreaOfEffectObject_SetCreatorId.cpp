#include "CCAreaOfEffectObject.h"
// Candidate for 0x007E4720 CCAreaOfEffectObject::SetCreatorId. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.


// FUNCTION: 0x007E4720
void CCAreaOfEffectObject::SetCreatorId(unsigned int creatorId)
{
    this->creatorId = creatorId;
}
