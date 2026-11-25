// Candidate for 0x00694E90 CCObject::FadeOutFinishedAnimation.

#include "AnimationEvent.h"  // verified class header (tools/adopt.py)


#include "AnimBase.h"

#include "CCObject.h"

// FUNCTION: 0x00694E90
bool CCObject::FadeOutFinishedAnimation(void* event)
{
    AnimationEvent* ev = (AnimationEvent*)event;
    unsigned int animId = ev->GetAnimationId();
    animBase->SetWeightById(animId, 0.0f, -1.0f, 0);
    animBase->StopAnimationById(animId);
    return true;
}
