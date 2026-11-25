// Candidate for 0x00696B50 CCObject::PlayOverlayAnimation.

#include "AnimBase.h"

#include "CCObject.h"

// FUNCTION: 0x00696B50
void CCObject::PlayOverlayAnimation(int animId, unsigned char force, float blend)
{
    AnimBase* ab = animBase;
    if (ab->GetAnimationState(animId) != 1 && ab->GetAnimationState(animId) != 2)
        return;
    if (force == 0 && animBase->GetWeightById(animId, 0) != 0.0f)
        return;
    animBase->PlayAnimationById(animId, 1.0f, 0.0f, 1.0f, blend, 0, false);
}
