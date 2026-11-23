#include "EffectVectorStorage.h"
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
class CGameEffect;
template<> std::vector<CGameEffect*>::vector(size_type);
template<> __declspec(nothrow) void std::vector<CGameEffect*>::_Tidy();
// Candidate for 0x006BCF50 CCCreature::UpdateAbilityEffectStatus. Check: python tools/daocheck.py <this file>

#include "CGameEffect.h"
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
class EffectGUIInfo {
public:
    void SyncFromEffect(CGameEffect* effect);
};

template<class T> struct StackReference { const T& value; StackReference(const T& v) : value(v) {} };
namespace Core {
    template<class T> bool __fastcall VectorContains(const std::vector<T>& values, StackReference<T> key);
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    using std::vector<T>::_Myfirst;
    using std::vector<T>::_Mylast;
    __forceinline ECDynArray(unsigned int count) : std::vector<T>(count) {}
    void ReserveIfAboveSize(unsigned int n);
    void push_back(const T& value);
    __forceinline unsigned int size() const { if (!_Myfirst) return 0; return (unsigned int)(_Mylast-_Myfirst); }
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) {
            if (!(i < size())) _invalid_parameter_noinfo();
            return _Myfirst[i];
        }
        return s_default;
    }
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    T* Get();
};
}

EffectGUIInfo* FindInListByAttribute0x58(int id, ECBase::ECDynArray<EffectGUIInfo*>* list);

class CCCreature {
public:
    char pad0[0x70];
    EffectsHolder effects;   // 0x70
    char pad1[0x5B8 - 0x70 - sizeof(EffectsHolder)];
    SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo*> > effectList;  // 0x5B8
    void RefreshPoolMemberState();
    void UpdateAbilityEffectStatus();
};

// FUNCTION: 0x006BCF50
void CCCreature::UpdateAbilityEffectStatus()
{
    RefreshPoolMemberState();
    ECBase::ECDynArray<CGameEffect*> abilityEffects(0);
    effects.GetAbilityEffects(&abilityEffects);
    ECBase::ECDynArray<unsigned int> seen(0);
    ((ECBase::ECDynArray<unsigned int>*)&seen)->ReserveIfAboveSize(abilityEffects._Myfirst == 0 ? 0 : (unsigned int)(abilityEffects._Mylast - abilityEffects._Myfirst));
    unsigned int i = 0;
loop:
    {
        if (i >= abilityEffects.size())
            goto done;
        unsigned int id = *(unsigned int*)((char*)abilityEffects[i] + 0x44);
        if (!Core::VectorContains(seen, StackReference<unsigned int>(id)))
        {
            id = *(unsigned int*)((char*)abilityEffects[i] + 0x44);
            seen.push_back(id);
            unsigned int id2 = *(unsigned int*)((char*)abilityEffects[i] + 0x44);
            EffectGUIInfo* g = FindInListByAttribute0x58(id2, this->effectList.Get());
            if (g != 0)
                g->SyncFromEffect(abilityEffects[i]);
        }
        ++i;
        goto loop;
    }
done:;
}






