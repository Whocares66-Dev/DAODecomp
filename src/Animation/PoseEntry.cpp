#include "FacialAnimation/FacialAnimationPlayer/PoseEntry.h"

typedef std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry>
    PoseEntries;

// The range erase at 0x0084F140 uses the element assignment operator.
// FUNCTION: 0x0084E9A0 FacialAnimation::FacialAnimationPlayer::PoseEntry::operator=
template PoseEntries::iterator PoseEntries::erase(PoseEntries::iterator,
                                                  PoseEntries::iterator);
