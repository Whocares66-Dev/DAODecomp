#include "Animation/AnimationManager.h"

// FUNCTION: 0x00810340
double Animation::AnimationManager::GetFrameDelta(bool game)
{
    if (game)
        return frameDelta88;
    return frameDelta80;
}
