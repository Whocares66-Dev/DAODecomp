// Candidate for 0x006956B0 CCObject::GetPlayingAnimation.

#include "AnimBase.h"


#include "CCObject.h"

// FUNCTION: 0x006956B0
int CCObject::GetPlayingAnimation()
{
    if (animBase != 0) {
        return animBase->currentAnimId;
    }
    return 0;
}
