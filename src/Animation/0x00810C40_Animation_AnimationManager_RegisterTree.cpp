#include "Animation/AnimationManager.h"
#include "Multithreading/ScopedLock.h"


// FUNCTION: 0x00810C40
void Animation::AnimationManager::RegisterTree(HandleArgument<AnimationTree> tree, const ECBase::ECString& name)
{
    Multithreading::ScopedLock lock(&this->mutexC0, false);
    lock.Lock(-1);
    ECBase::ECString s;
    name.ToLowerAscii(s);
    Multithreading::SynchSafePointer<AnimationTree>& slot = this->trees.map[s];
    tree.AssignTo(slot);
    this->trees.map[s].MakeWeak();
    lock.Unlock();
}
