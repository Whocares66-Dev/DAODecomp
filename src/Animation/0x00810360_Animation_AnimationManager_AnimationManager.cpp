#include "Animation/AnimationManager.h"

// FUNCTION: 0x00810360
Animation::AnimationManager::~AnimationManager()
{
    if (unk90 != 0) {
        unk90->vf00(1);
    }
    FlushCache();
}
