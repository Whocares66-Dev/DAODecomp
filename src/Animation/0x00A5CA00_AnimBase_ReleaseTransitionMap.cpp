// Candidate for 0x00A5CA00 AnimBase::ReleaseTransitionMap.

class AnimTbi {
public:
    void Release();
};

#include "AnimBase.h"


// FUNCTION: 0x00A5CA00
void AnimBase::ReleaseTransitionMap()
{
    if (transitionMap != 0) {
        transitionMap->Release();
        transitionMap = 0;
    }
}
