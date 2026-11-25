// Candidate for 0x00696BD0 CCObject::OnAnimEventBlendStart.

#include "AnimationEvent.h"  // verified class header (tools/adopt.py)


#include "AnimBase.h"


#include "CCObject.h"

// FUNCTION: 0x00696BD0
unsigned char CCObject::OnAnimEventBlendStart(void* eventRecord)
{
    unsigned int animId = ((AnimationEvent*)eventRecord)->GetAnimationId();
    AnimBase* b = animBase;
    do {
        if (b->GetAnimationState(animId) == 1) break;
        if (b->GetAnimationState(animId) == 2) break;
        return OnAnimEventAnimationDone(eventRecord);
    } while (false);
    animBase->SetWeightById(animId, 1e-6f, 3.0f, 0);
    return 1;
}
