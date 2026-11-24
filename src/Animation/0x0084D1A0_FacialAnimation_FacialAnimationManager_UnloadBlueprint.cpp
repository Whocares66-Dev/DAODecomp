#include "ECBase/ECString.h"
// Candidate for 0x0084D1A0 FacialAnimation::FacialAnimationManager::UnloadBlueprint.

extern int DAT_00c39f04;

#include <Multithreading/ScopedLock.h>

class StringMap {
public:
    int pad[0x48 / 4];
    int* FindOrDefault(ECBase::ECString* key);
};

namespace OC3Ent {
namespace Face {
class FxActor {
public:
    static bool __cdecl RemoveActor(FxActor* actor);
};
}
}

namespace FacialAnimation {
class FacialAnimationManager {
public:
    int pad0[0x60 / 4];
    StringMap unk60;
    int mutexA8;
    static ECBase::ECString s_fxaExtension;
    void EraseBlueprint(ECBase::ECString* name);
    bool UnloadBlueprint(ECBase::ECString* name);
};
}

static __forceinline ECBase::ECString* AsScript(const ECBase::ECString& s)
{
    return (ECBase::ECString*)&s;
}

// FUNCTION: 0x0084D1A0
bool FacialAnimation::FacialAnimationManager::UnloadBlueprint(ECBase::ECString* name)
{
    Multithreading::ScopedLock lock(&this->mutexA8, false);
    lock.Lock(-1);
    ECBase::ECString key;
    if (name->EndsWithNoCase(s_fxaExtension, DAT_00c39f04)) {
        int n = name->size() - DAT_00c39f04;
        AsScript(((ECBase::ECString*)name)->Left(n))->ToLowerAscii(key);
    } else {
        ((ECBase::ECString*)name)->ToLowerAscii(key);
    }
    int* p = unk60.FindOrDefault(&key);
    if (*p == 0) return false;
    OC3Ent::Face::FxActor* id = ((OC3Ent::Face::FxActor**)*p)[1];
    ((FacialAnimationManager*)&unk60)->EraseBlueprint(&key);
    bool result = OC3Ent::Face::FxActor::RemoveActor(id);
    if (result == false) return false;
    return true;
}

