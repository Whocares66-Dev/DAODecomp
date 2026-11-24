#include "Animation/AnimationManager.h"
#include "Multithreading/ScopedLock.h"

// ECString::ToLowerAscii(ECString&) const (0x004C3A50, the address library's name) is not in ECString.h yet; this
// view stands in for it (listed in dev/2026-11-24-cluster-AT.md).
class String { public: ECBase::ECString* ToLowerAscii(ECBase::ECString* out); };

// FUNCTION: 0x0080F650
Multithreading::SynchSafePointer<Animation::AnimationTree> Animation::AnimationManager::FindTree(const ECBase::ECString& name) {
    Multithreading::ScopedLock lock(&mutexC0, false);
    lock.Lock(-1);
    static ECBase::ECString s_keyString;
    ((String*)&name)->ToLowerAscii(&s_keyString);
    Multithreading::SynchSafePointer<AnimationTree> out(0);
    WStringMap<Multithreading::SynchSafePointer<AnimationTree> >::FindResult r = trees.Find(s_keyString);
    if (r.found) {
        const Multithreading::SynchSafePointer<AnimationTree>& v = r.it->second;
        out = v;
        if (out.target != 0) out.CommitReference();
    }
    lock.Unlock();
    return out;
}
