// Isolate the unused STL vector and folded helper declarations in the headers.
#define vector NativeVector
#include "SmartData/IAttribute.h"
#undef vector
#define Stub EffectsStub
#define vector EffectsVector
#include "EffectsHolder.h"
#undef vector
#undef Stub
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
class EffectGUIInfo {
public:
    int unk0[0x98/4];
    EffectGUIInfo();
    void SyncFromEffect(CGameEffect* effect);
};
namespace SmartData {
template<class T> class Attribute : public IAttribute {
public:
    T* Get();
    virtual void* FindMember(unsigned int);
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual unsigned int GetMemberId(void*);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
};
}
class CCCreature {
public:
    int pad0[0x70 / 4];
    EffectsHolder effects;
    int pad1[(0x5B8 - 0x78) / 4];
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
        unsigned int id = *(unsigned int*)((char*)abilityEffects[i] + 0x44);
        if (!Core::VectorContains(seen, id, id))
        {
            id = *(unsigned int*)((char*)abilityEffects[i] + 0x44);
            seen.push_back(id);
            EffectGUIInfo* e = new EffectGUIInfo;
            e->SyncFromEffect(abilityEffects[i]);
            list->push_back(e);
        }
    }
    attr->NotifyObservers();
}

