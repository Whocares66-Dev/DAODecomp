#include <vector>
#include "FacialAnimation/FacialAnimationManager.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Multithreading/ScopedLock.h"

// FUNCTION: 0x0084D3A0
void* FacialAnimation::FacialAnimationManager::CreatePlayer(void* blueprint)
{
    Multithreading::ScopedLock lock(&mutexA8, false);
    lock.Lock(-1);
    blueprint = FacialAnimationPlayer::Create((FacialAnimationBlueprint*)blueprint);
    if (!blueprint) {
        return 0;
    }
    reinterpret_cast<std::vector<unsigned int>*>(&players)->push_back(*reinterpret_cast<unsigned int*>(&blueprint));
    return blueprint;
}
