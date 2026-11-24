#include "Animation/AnimationManager.h"
#include "Multithreading/ScopedLock.h"

// ECString::ToLowerAscii(ECString&) const (0x004C3A50, the address library's name) is not in ECString.h yet; this
// view stands in for it (listed in dev/2026-11-24-cluster-AT.md).
class String { public: ECBase::ECString* ToLowerAscii(ECBase::ECString* out); };

// FUNCTION: 0x00810B50
void Animation::AnimationManager::RegisterAnimation(HandleArgument<ModelAnimation> clip, const ECBase::ECString& name)
{
    Multithreading::ScopedLock lock(&this->mutexC0, false);
    lock.Lock(-1);
    ECBase::ECString s;
    ((String*)&name)->ToLowerAscii(&s);
    Multithreading::SynchSafePointer<ModelAnimation>& slot = this->animations.map[s];
    clip.AssignTo(slot);
    this->animations.map[s].MakeWeak();
    lock.Unlock();
}
