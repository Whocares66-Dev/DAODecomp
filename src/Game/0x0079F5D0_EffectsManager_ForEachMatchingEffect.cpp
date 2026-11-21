// Candidate for 0x0079F5D0 EffectsManager::ForEachMatchingEffect.

class EffectList;
class EffectMatcherVector {
public:
    bool MatchesAll(void* effect);
};

class Stub {
public:
    void* GetAddress_0x4();
};

class EffectList {
public:
    void RemoveEffect(void** effect);
};

class EffectHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual EffectList* GetEffects();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void OnEffectsChanged();
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    // VC8 _SECURE_SCL operator[]: the check is folded away by the loop condition,
    // and its presence is what keeps the loop unrotated (as in the original).
    T& operator[](unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return (*(first + n));
    }
    static T s_default;
    T* AtPtr(unsigned n) { if (n < size()) return &(*this)[n]; return &s_default; }
    int unk00;
    T* first;
    T* last;
    T* end;
};
}

class EffectsManager {
public:
    void ForEachMatchingEffect(EffectHolder* holder, EffectMatcherVector* filter, int (EffectsManager::*callback)(void*, void*));
};

// FUNCTION: 0x0079F5D0
void EffectsManager::ForEachMatchingEffect(EffectHolder* holder, EffectMatcherVector* filter, int (EffectsManager::*callback)(void*, void*))
{
    EffectHolder* owner = holder;
    EffectList* list = owner->GetEffects();
    if (list != 0) {
        bool changed = false;
        std::vector<void*> effects(*(std::vector<void*>*)((Stub*)list)->GetAddress_0x4());
        for (unsigned i = 0; i < effects.size(); i++) {
            void* effect = *effects.AtPtr(i);
            if (effect != 0 && filter->MatchesAll(effect) && (this->*callback)(owner, effect) == 1) {
                list->RemoveEffect(&effect);
                changed = true;
            }
        }
        if (changed) {
            owner->OnEffectsChanged();
        }
    }
}
