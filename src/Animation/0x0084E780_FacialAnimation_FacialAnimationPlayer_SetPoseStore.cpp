// Candidate for 0x0084E780 FacialAnimation::FacialAnimationPlayer::SetPoseStore. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "FacialAnimation/FacialAnimationPlayer.h"


// FUNCTION: 0x0084E780
bool FacialAnimation::FacialAnimationPlayer::SetPoseStore(void* store)
{
    poseStore = store;
    return true;
}
