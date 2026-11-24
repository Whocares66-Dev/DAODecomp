#include <windows.h>
#include <Multithreading/ScopedLock.h>
#include "WStringMap.h"
#include "Multithreading/SynchSafePointer.h"

class String { public: ECBase::ECString* ToLowerAscii(ECBase::ECString* out); };
namespace Animation {
class AnimationManager {
public:
    virtual Multithreading::SynchSafePointer<int> FindTree(String* name);
    int pad4[0x30 / 4];
    WStringMap<Multithreading::SynchSafePointer<int> > trees;  // +0x34
    char pad64[0xC0 - 0x64];
    Multithreading::Mutex mutexC0;
};
}
// FUNCTION: 0x0080F650
Multithreading::SynchSafePointer<int> Animation::AnimationManager::FindTree(String* name) {
    Multithreading::ScopedLock lock(&mutexC0, false);
    lock.Lock(-1);
    static ECBase::ECString s_keyString;
    name->ToLowerAscii(&s_keyString);
    Multithreading::SynchSafePointer<int> out(0);
    WStringMap<Multithreading::SynchSafePointer<int> >::FindResult r = trees.Find(s_keyString);
    if (r.found) {
        const Multithreading::SynchSafePointer<int>& v = r.it->second;
        out = v;
        if (out.target != 0) out.CommitReference();
    }
    lock.Unlock();
    return out;
}
