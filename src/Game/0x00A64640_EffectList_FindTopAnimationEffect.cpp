extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template <class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T* At(unsigned i) {
        if (i < size()) return &(*this)[i];
        return &s_default;
    }
    static T s_default;
};
}

class CGameEffect {
public:
    int GetAnimationPriority();
};

class EffectList {
public:
    CGameEffect* FindTopAnimationEffect();

    CGameEffect* topAnimationEffect;
    ECBase::ECDynArray<CGameEffect*> effects;
};

// FUNCTION: 0x00A64640
CGameEffect* EffectList::FindTopAnimationEffect() {
    CGameEffect* held = 0;
    for (int i = (effects.first == 0 ? 0 : (int)(effects.last - effects.first)) - 1; i >= 0; --i) {
        CGameEffect* e = *effects.At(i);
        if (e && e->GetAnimationPriority() > 0) {
            if (!held || e->GetAnimationPriority() > held->GetAnimationPriority()) {
                held = e;
            }
        }
    }
    return held;
}

