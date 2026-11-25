// Candidate for 0x006956B0 CCObject::GetPlayingAnimation.

class AnimBase {
public:
    int pad0[0x4F];
    int currentAnimId;
};

#include "CCObject.h"

// FUNCTION: 0x006956B0
int CCObject::GetPlayingAnimation()
{
    if (animBase != 0) {
        return animBase->currentAnimId;
    }
    return 0;
}
