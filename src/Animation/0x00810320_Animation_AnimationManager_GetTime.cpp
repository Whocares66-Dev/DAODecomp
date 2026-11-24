#include "Animation/AnimationManager.h"

// FUNCTION: 0x00810320
double Animation::AnimationManager::GetTime(bool game)
{
    if (game) {
        return time78;
    }
    return time70;
}
