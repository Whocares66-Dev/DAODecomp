#include "Animation/AnimationManager.h"

// FUNCTION: 0x0080F8B0
Multithreading::SynchSafePointer<Animation::ModelAnimation> Animation::AnimationManager::GetAnimation(const ECBase::ECString& name)
{
    Multithreading::SynchSafePointer<ModelAnimation> local = this->FindAnimation(name);
    if (local.target != 0) {
        return local;
    }
    return this->LoadAnimation(name);
}
