extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned Count() const { return first == 0 ? 0 : (unsigned)(last-first); }
    T& operator[](unsigned i) {
        if (!(i < Count())) _invalid_parameter_noinfo();
        return first[i];
    }
    T* At(unsigned i) {
        if (i < Count()) return &(*this)[i];
        return &s_default;
    }
    static T s_default;
};
}
#include "CGameEffect.h"
#include "Stub.h"

class EffectList {
public:
    unsigned GetEffectFlags();
    CGameEffect* topAnimationEffect;
    ECBase::ECDynArray<CGameEffect*> effects;
};
// FUNCTION: 0x00A646E0
unsigned EffectList::GetEffectFlags() {
    unsigned flags = 0;
    for (unsigned i = 0; i < effects.Count(); ++i) {
        CGameEffect* e = *effects.At(i);
        if (e != 0 && e->invalid == 0) flags |= reinterpret_cast<Stub*>(e)->GetDword_0x3C();
    }
    return flags;
}
