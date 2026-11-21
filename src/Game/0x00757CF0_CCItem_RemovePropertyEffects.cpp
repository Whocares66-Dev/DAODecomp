#include "CGameObject.h"
namespace std {
template<class T> class vector { public: int pad[4]; void clear(bool release); void _Tidy() throw(); ~vector() { _Tidy(); } };
}
class CGameEffect;
struct EffectMatcher {
    bool (__stdcall *fn)(CGameEffect*, int);
    unsigned int arg;
    bool flag;
    static bool __stdcall IdIs(CGameEffect*, int);
};
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray { public:
    int unk0; T* first; T* last; T* capacity;
    static T s_default;
    void Clear(bool release);
    __forceinline unsigned size() { return first ? (unsigned)(last-first) : 0; }
    struct Range { T* begin; unsigned count; };
    __forceinline Range range() { Range r = {first, size()}; return r; }
    __forceinline T& Checked(unsigned i) {
        if (i >= size()) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        Range r = range();
        if (i < r.count) return Checked(i);
        return s_default;
    }
};
}
class EffectMatcherVector : public std::vector<void*> { public:
    EffectMatcherVector(unsigned count);
    void PushBack(EffectMatcher*);
    __forceinline void PushBackMatcher(bool (__stdcall *fn)(CGameEffect*, int), unsigned id, bool flag) {
        EffectMatcher m;
        m.fn=fn; m.arg=id; m.flag=flag;
        PushBack(&m);
    }
};
class EffectsHolder { public:
    virtual ~EffectsHolder(); virtual void vf04(); virtual void vf08(); virtual int GetDefaultEffectFlags();
    void RemoveMatchingEffects(EffectMatcherVector*, bool);
    bool notify; bool immediate;
};
class CCObject : public CGameObject { public:
    char pad18[0x70-0x18]; EffectsHolder effects;
    char pad78[0x440-0x78];
};
typedef SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> IntAttribute;
namespace SmartData {
template<> class Attribute<ECBase::ECDynArray<IntAttribute>, NoMemberLookup, InternalStorage, ObserverNotification> { public:
    int unk0[3]; ECBase::ECDynArray<IntAttribute> value;
    __declspec(noinline) ECBase::ECDynArray<IntAttribute>& Get() { return value; }
};
}
class CCItem : public CCObject { public:
    char pad440[0x680-0x440];
    SmartData::Attribute<ECBase::ECDynArray<IntAttribute>,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> properties;
    char pad69C[0x6b8-0x69c];
    ECBase::ECDynArray<int> propertyEffectIds;
    ECBase::ECDynArray<int> propertyVfxIds;
    int currentVfxPropertyId; unsigned currentVfxPower;
    void RemovePropertyEffects(CCObject* creature, unsigned index);
};
// FUNCTION: 0x00757CF0
void CCItem::RemovePropertyEffects(CCObject* creature, unsigned index) {
    EffectMatcherVector matchers(0);
    matchers.PushBackMatcher(&EffectMatcher::IdIs, propertyEffectIds[index], false);
    creature->effects.RemoveMatchingEffects(&matchers,true);
    propertyEffectIds[index] = -1;
    ((std::vector<EffectMatcher>*)&matchers)->clear(false);
    matchers.PushBackMatcher(&EffectMatcher::IdIs, propertyVfxIds[index], false);
    effects.immediate = true;
    effects.RemoveMatchingEffects(&matchers,true);
    effects.immediate = false;
    propertyVfxIds[index] = -1;
    if (properties.Get()[index].Get() == currentVfxPropertyId) {
        currentVfxPropertyId = 200000; currentVfxPower = 0;
    }
    vf64();
}
