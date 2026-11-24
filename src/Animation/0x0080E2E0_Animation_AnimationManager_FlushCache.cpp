#include "Animation/AnimationManager.h"

// FUNCTION: 0x0080E2E0
void Animation::AnimationManager::FlushCache()
{
    PurgeReleased();
}
