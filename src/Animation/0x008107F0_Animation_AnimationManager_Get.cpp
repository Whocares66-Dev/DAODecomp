#include "Animation/AnimationManager.h"

// FUNCTION: 0x008107F0
Animation::AnimationManager* Animation::AnimationManager::Get()
{
    static Animation::AnimationManager s_instance;
    return &s_instance;
}
