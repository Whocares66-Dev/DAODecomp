// Candidate for 0x00752B80 CCItem::ReleaseAnimation.
#include "CCItem.h"
#include "AnimBase.h"

// FUNCTION: 0x00752B80
void CCItem::ReleaseAnimation()
{
    AnimBase* anim = (AnimBase*)GetAnimation();
    if (anim != 0) {
        anim->Unload();
    }
}
