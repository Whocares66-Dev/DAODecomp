// Candidate for 0x00694DB0 CCObject::CreateAnimBase.

#include "AnimBase.h"


#include "CCObject.h"

// FUNCTION: 0x00694DB0
bool CCObject::CreateAnimBase(int arg)
{
    bool wasCreated = animBaseCreated == 0;
    animBaseCreated = 1;
    if (animBase == 0) {
        animBase = AnimBase::Create(arg);
    }
    return wasCreated;
}
