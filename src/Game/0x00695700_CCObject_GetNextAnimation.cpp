// Candidate for 0x00695700 CCObject::GetNextAnimation.

#include "AnimBase.h"


#include "CCObject.h"

// FUNCTION: 0x00695700
int CCObject::GetNextAnimation()
{
    if (animBase != 0)
        return animBase->nextAnimId;
    return 0;
}
