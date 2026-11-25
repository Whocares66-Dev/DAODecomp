#include "Animation/KeyTrack.h"
#include "GdaTables.h"
#include "CCCreature.h"
#include <stdlib.h>

// The two names are the caller's temporaries (no /GS buffer cookie); the second is built first.
static __forceinline void PlayNamed(CCObject* self, unsigned int anim, float speed, float blend,
                                    const ECBase::ECString& name1, const ECBase::ECString& name2)
{
    self->PlayOnAnimBase(anim, speed, blend, 0.0f, (ECBase::ECString*)&name1, (ECBase::ECString*)&name2, 1);
}

// FUNCTION: 0x0069B3D0
void CCObject::Play(int animId, float speed, float blend, unsigned char flag)
{
    if (blend <= -2.0f) {
        // The library names 0x006957A0 CCCreature::AnimationStepLength and 0x00694FE0 Animation::BlendLength; both take this CCObject in ecx.
        int iVar3 = ((CCCreature*)this)->AnimationStepLength(animId);
        iVar3 = ((Animation*)this)->BlendLength(iVar3, blend);
        blend = (float)(1000.0 / iVar3);
    }
    if (GdaTables::AnimTypeHasFlag(animId, 2) != 1) {
        if (HasAnimation(animId)) {
            if (animBase != 0) {
                if (animId == 1) {
                    int r = rand();
                    // animId is 1 here; retaining it in the divisor produces VC8's idiv.
                    float jitter = (float)(r % (90 * animId)) / 100.0 - 0.44999998807907104;
                    speed = jitter + speed;
                }
                PlayNamed(this, animId, speed, blend, L"", L"");
                field3D0 = 0;
            }
        } else {
            if (GetCreature() == 0) return;
            int anim = GdaTables::GetAnimReplacement((unsigned short)animId);
            if (!HasAnimation(anim)) return;
            PlayNamed(this, anim, speed, blend, L"", L"");
            field3D0 = 0;
        }
        OnAnimationPlayed();
    } else {
        if (IsAnimationLooping(animId) == 1)
            QueueLoopingAnimationRequest(animId, -1, speed, 0);
        else
            QueueOnceAnimationRequest(animId, 0, speed, 0);
    }
}


