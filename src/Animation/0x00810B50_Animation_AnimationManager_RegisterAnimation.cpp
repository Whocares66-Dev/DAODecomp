#include "Animation/AnimationManager.h"
#include "Multithreading/ScopedLock.h"


// FUNCTION: 0x00810B50
void Animation::AnimationManager::RegisterAnimation(HandleArgument<ModelAnimation> clip, const ECBase::ECString& name)
{
    Multithreading::ScopedLock lock(&this->mutexC0, false);
    lock.Lock(-1);
    ECBase::ECString s;
    name.ToLowerAscii(s);
    Multithreading::SynchSafePointer<ModelAnimation>& slot = this->animations.map[s];
    clip.AssignTo(slot);
    this->animations.map[s].MakeWeak();
    lock.Unlock();
}
