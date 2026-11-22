extern "C" void _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    __declspec(noalias) void push_back(const T& value);
    void _Tidy() throw();
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    __forceinline T& operator[](unsigned int i) {
        if (i >= size()) _invalid_parameter_noinfo();
        return first[i];
    }
    int unk0;
    T* first;
    T* last;
    T* end;
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count) : std::vector<T>(count) {}
    void DestroyAll(char freeStorage);
    void ReserveIfAboveSize(unsigned int n);
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
namespace Core {
template<class T> __declspec(noalias) bool __fastcall VectorContains(const std::vector<T>& values, unsigned int keyValue, const T& key);
}
class CGameEffect {
public:
    int unk0[0x44/4];
    unsigned int abilityId;
};
class EffectGUIInfo {
public:
    int unk0[0x98/4];
    EffectGUIInfo();
    void SyncFromEffect(CGameEffect* effect);
};
class EffectsHolder {
public:
    void GetAbilityEffects(std::vector<CGameEffect*>* out);
};
namespace SmartData {
class IAttribute {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void NotifyObservers();
};
template<class T> class Attribute : public IAttribute {
public:
    T* Get();
};
}
class CCCreature {
public:
    int pad0[0x70 / 4];
    EffectsHolder effects;
    int pad1[(0x5B8 - 0x74) / 4];
    SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo*> > effectList;
    void RefreshEffectList();
};
// FUNCTION: 0x006B9470
void CCCreature::RefreshEffectList()
{
    ECBase::ECDynArray<CGameEffect*> abilityEffects(0);
    effects.GetAbilityEffects(&abilityEffects);
    SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo*> >* attr = &effectList;
    ECBase::ECDynArray<EffectGUIInfo*>* list = attr->Get();
    list->DestroyAll(0);
    ECBase::ECDynArray<unsigned int> seen(0);
    seen.ReserveIfAboveSize(abilityEffects.size());
    for (unsigned int i = 0; i < abilityEffects.size(); ++i)
    {
        unsigned int id = abilityEffects[i]->abilityId;
        if (!Core::VectorContains(seen, id, id))
        {
            id = abilityEffects[i]->abilityId;
            seen.push_back(id);
            EffectGUIInfo* e = new EffectGUIInfo;
            e->SyncFromEffect(abilityEffects[i]);
            list->push_back(e);
        }
    }
    attr->NotifyObservers();
}

