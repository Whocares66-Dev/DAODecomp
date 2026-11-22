#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "SmartData/IAttribute.h"

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:

    using std::vector<T>::_Myfirst;
    using std::vector<T>::_Mylast;
    static T s_default;
    __forceinline T& operator[](unsigned i) { if (i < size()) return std::vector<T>::operator[](i); return s_default; }
};
}
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L=NoMemberLookup, class S=InternalStorage, class N=ObserverNotification>
class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void Set(T value);
    int unk4, unk8;
    T value;
    __declspec(noinline) T Get() { return value; }
    Attribute& operator+=(int amount);
};
template<class T, class L, class S, class N>
class Attribute<ECBase::ECDynArray<T>,L,S,N> : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    int unk4, unk8;
    ECBase::ECDynArray<T> value;
    ECBase::ECDynArray<T>& Get();
};
}
#include "CRules.h"
extern CRules* g_rules;
class CCItem;
class CClientExoApp { public: CCItem* GetItemById(unsigned id); };
extern CClientExoApp* g_clientExoApp;
class CCItem {
public:
    int pad0[0x4bc/4];
    SmartData::Attribute<ECBase::ECDynArray<unsigned> > runeSlots;
    int pad4D8[(0x4fc-0x4d8)/4];
    SmartData::Attribute<int> materialType;
    int pad50C[(0x5a8-0x50c)/4];
    SmartData::Attribute<int> cost;
    int baseCost;
    int pad5BC[(0x680-0x5bc)/4];
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> > > properties, propertyPowers;
    int GetBaseItemType();
    void RecalculateCost();
};
// FUNCTION: 0x00755430
void CCItem::RecalculateCost()
{
    float scale = 1.0f;
    int row = 1;
    C2DASource* t = g_rules->gdaStore->FindTable(0x59);
    if (t) t->GetIntByRowId(materialType.Get(), 0x56bce3d9, &row);
    t = g_rules->gdaStore->FindTable(0x9f);
    if (t) t->GetFloatByRowId(row, 0x74e8ea95, &scale);
    SmartData::Attribute<int>* cost = &this->cost;
    cost->Set((int)(baseCost * scale));
    ECBase::ECDynArray<SmartData::Attribute<int> >* props = &properties.Get();
    unsigned n = props->size();
    ECBase::ECDynArray<SmartData::Attribute<int> >* powers = &propertyPowers.Get();
    unsigned m = powers->size();
    if (n == m) {
        unsigned i = 0;
        if (i < n) do {
            int mult = 0;
            t = g_rules->gdaStore->FindTable(0x6b);
            if (t) t->GetIntByRowId((*props)[i].Get(), 0xb28db889, &mult);
            int amount = (*powers)[i].Get();
            amount *= mult;
            *cost += amount;
        } while (++i < n);
        if (GetBaseItemType() == 7 && cost->Get() > 0) {
            int v = (int)(cost->Get() * 0.33);
            if (v > 1) v = (int)(cost->Get() * 0.33);
            else v = 1;
            cost->Set(v);
        }
    }
    ECBase::ECDynArray<unsigned>* runes = &runeSlots.Get();
    unsigned rn = runes->size();
    for (unsigned i = 0; i < rn; ++i) {
        unsigned id = (*runes)[i];
        if (id != 0xffffffff) {
            CCItem* item = g_clientExoApp->GetItemById(id);
            if (item) *cost += item->cost.Get();
        }
    }
}
