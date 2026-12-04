#include "AnimationPlacement.h"
#include <new>

// FUNCTION: 0x007A23F0
inline __declspec(noinline) AnimationPlacement::AnimationPlacement()
    : hasTargetYaw(false), hasTargetPosition(false), pos(0.0f, 0.0f, 0.0f)
{
    unk28 = false;
    targetYaw = 0.0f;
    rootMotionDurationFraction = 1.0f;
}

AnimationPlacement *dao_emit_AnimationPlacement_ctor(void *mem)
{
    return ::new (mem) AnimationPlacement();
}
