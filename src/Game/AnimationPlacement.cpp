#include "AnimationPlacement.h"

// FUNCTION: 0x007A23F0
AnimationPlacement::AnimationPlacement() : hasTargetYaw(false), hasTargetPosition(false), pos(0.0f, 0.0f, 0.0f)
{
    unk28 = false;
    targetYaw = 0.0f;
    rootMotionDurationFraction = 1.0f;
}
