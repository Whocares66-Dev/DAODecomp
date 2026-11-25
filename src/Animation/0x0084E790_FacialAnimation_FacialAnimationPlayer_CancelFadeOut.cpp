// Candidate for 0x0084E790 FacialAnimation::FacialAnimationPlayer::CancelFadeOut. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "FacialAnimation/FacialAnimationPlayer.h"


// FUNCTION: 0x0084E790
bool FacialAnimation::FacialAnimationPlayer::CancelFadeOut()
{
    this->fadeOutStartTime = -1.0;
    return true;
}
