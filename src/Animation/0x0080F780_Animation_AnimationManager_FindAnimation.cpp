#include <windows.h>
#include <Multithreading/ScopedLock.h>
#include "WStringMap.h"
#include "Multithreading/SynchSafePointer.h"

class String { public: ECBase::ECString* ToLowerAscii(ECBase::ECString* out); };
namespace Animation {
class AnimationManager {
public:
    virtual Multithreading::SynchSafePointer<int> FindAnimation(String* name);
    WStringMap<Multithreading::SynchSafePointer<int> > animations;  // +0x04
    char pad34[0xC0 - 0x34];
    Multithreading::Mutex mutexC0;
};
}
// FUNCTION: 0x0080F780
Multithreading::SynchSafePointer<int> Animation::AnimationManager::FindAnimation(String* name) {
    Multithreading::ScopedLock lock(&mutexC0, false);
    lock.Lock(-1);
    static ECBase::ECString s_keyString;
    name->ToLowerAscii(&s_keyString);
    Multithreading::SynchSafePointer<int> out(0);
    WStringMap<Multithreading::SynchSafePointer<int> >::FindResult r = animations.Find(s_keyString);
    if (r.found) {
        const Multithreading::SynchSafePointer<int>& v = r.it->second;
        out = v;
        if (out.target != 0) out.CommitReference();
    }
    lock.Unlock();
    return out;
}
