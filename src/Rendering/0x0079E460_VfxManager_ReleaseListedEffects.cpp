#include "CCVisualEffectPool.h"
#include "ECBase/ECDynArray.h"
#include <utility>

typedef std::pair<unsigned int, CCVisualEffect*> VfxKept;

namespace ECBase {
// out of line in the exe (0x0079E110)
template<> void ECDynArray<VfxKept>::Clear(bool release);
}

// The address library names the folded range body 0x00548C40 Core::GetVectorRange<..>, a member of a class named Core
// that it also calls the array's base; the exe calls it on the array.
struct Core {
    template<class T> void GetVectorRange(T** begin, T** end);
};

class VfxManager {
public:
    void ReleaseListedEffects();
    char pad0[0x64];
    ECBase::ECDynArray<VfxKept> kept;
};

// FUNCTION: 0x0079E460
void VfxManager::ReleaseListedEffects()
{
    VfxKept* begin;
    VfxKept* end;
    ECBase::ECDynArray<VfxKept>* k = &kept;
    ((Core*)k)->GetVectorRange<VfxKept>(&begin, &end);
    VfxKept* p = begin;
    VfxKept* e = end;
    while (p < e) {
        ((CCVisualEffectPool*)this)->Release(&p->second);
        ++p;
    }
    k->Clear(false);
}
