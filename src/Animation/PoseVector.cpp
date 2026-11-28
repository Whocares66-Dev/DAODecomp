#include "FacialAnimation/FacialAnimationPlayer/PoseVector.h"

// FUNCTION: 0x008507C0
FacialAnimation::FacialAnimationPlayer::PoseVector::PoseVector(unsigned int count)
{
    if (count > 0)
    {
        resize(count, PoseEntry());
    }
}

// FUNCTION: 0x00850850
void FacialAnimation::FacialAnimationPlayer::PoseVector::Resize(unsigned int count)
{
    resize(count, PoseEntry());
}

// FUNCTION: 0x00850890
void FacialAnimation::FacialAnimationPlayer::PoseVector::Clear(bool release)
{
    if (release)
    {
        clear();
        std::vector<PoseEntry>().swap(*this);
    }
    else if (size() != 0)
    {
        resize(0, PoseEntry());
    }
}
