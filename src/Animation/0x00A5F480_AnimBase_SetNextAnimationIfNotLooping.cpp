namespace GdaTables {
unsigned int __cdecl GetAnimTransitionTo(unsigned int animId);
}

#include "AnimBase.h"


// FUNCTION: 0x00A5F480
void AnimBase::SetNextAnimationIfNotLooping(unsigned int animId)
{
    if (!IsAnimationLooping(animId)) {
        unsigned int t = GdaTables::GetAnimTransitionTo(animId);
        if (t != 0) {
            nextAnimId = (unsigned short)t;
        }
    }
}
