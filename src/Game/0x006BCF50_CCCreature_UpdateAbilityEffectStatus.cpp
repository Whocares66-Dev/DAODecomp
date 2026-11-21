// Candidate for 0x006BCF50 CCCreature::UpdateAbilityEffectStatus. Check: python tools/daocheck.py <this file>

namespace std { template<class T> class vector; }
class CGameEffect {
public:
    int unk00[0x44 / 4];
    unsigned int abilityId;
};

class EffectGUIInfo {
public:
    void SyncFromEffect(CGameEffect* effect);
};

template<class T> struct StackReference { const T& value; StackReference(const T& v) : value(v) {} };
namespace Core {
    template<class T> bool __fastcall VectorContains(const std::vector<T>& values, StackReference<T> key);
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void push_back(const T& value);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned int size() const { if (!first) return 0; return (unsigned int)(last-first); }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    int unk00;
    T* first;
    T* last;
    T* end;
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    __forceinline ECDynArray(unsigned int count) : std::vector<T>(count) {}
    void ReserveIfAboveSize(unsigned int n);
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) return std::vector<T>::operator[](i);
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

class EffectsHolder {
public:
    void GetAbilityEffects(std::vector<CGameEffect*>* out);
};

EffectGUIInfo* FindInListByAttribute0x58(int id, ECBase::ECDynArray<EffectGUIInfo*>* list);

class CCCreature {
public:
    char pad0[0x70];
    EffectsHolder effects;   // 0x70
    char pad1[0x5B8 - 0x70 - 1];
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
    ((ECBase::ECDynArray<unsigned int>*)&seen)->ReserveIfAboveSize(abilityEffects.first == 0 ? 0 : (unsigned int)(abilityEffects.last - abilityEffects.first));
    unsigned int i = 0;
loop:
    {
        if (i >= abilityEffects.size())
            goto done;
        unsigned int id = abilityEffects[i]->abilityId;
        if (!Core::VectorContains(seen, StackReference<unsigned int>(id)))
        {
            id = abilityEffects[i]->abilityId;
            seen.push_back(id);
            unsigned int id2 = abilityEffects[i]->abilityId;
            EffectGUIInfo* g = FindInListByAttribute0x58(id2, this->effectList.Get());
            if (g != 0)
                g->SyncFromEffect(abilityEffects[i]);
        }
        ++i;
        goto loop;
    }
done:;
}






