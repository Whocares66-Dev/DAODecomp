#define _HASH_MAP_ // This declaration only needs IAttribute, without STL definitions.
#include "SmartData/IAttribute.h"
class CCCreature;
class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;
void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    int pad0;
    T* first;
    T* last;
    T* end;
    unsigned size();
    void* insert(void* result, void* container, void* where, void* value);
    __forceinline unsigned Count() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline unsigned Capacity() const { return first == 0 ? 0 : (unsigned)(end-first); }
    __forceinline void push_back(const T& val)
    {
        int tmp[2];
        if (Count() < Capacity()) {
            T* q = last;
            *q = val;
            last = q + 1;
        } else {
            T* w = last;
            if (first > w) _invalid_parameter_noinfo();
            insert(tmp, this, w, (void*)&val);
        }
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    void Clear(bool b);
    void FUN_005198D0(bool b);
    __forceinline unsigned Count() const {
        return this->first == 0 ? 0 : (unsigned)(this->last - this->first);
    }
    __forceinline const T& checked(unsigned i) const {
        if (i >= Count()) _invalid_parameter_noinfo();
        return this->first[i];
    }
    __forceinline const T& operator[](unsigned i) const {
        if (i < Count()) return checked(i);
        return s_default;
    }
};
}

class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};

template<class T> __forceinline void AppendUnique(std::vector<T>* array, T value)
{
    T key = value;
    if (((Core*)array)->VectorIndexOf<T>(&key) == -1) {
        int tmp[2];
        if (array->Count() < array->Capacity()) {
            T* q = array->last;
            *q = value;
            array->last = q+1;
        } else {
            T* w = array->last;
            if (array->first > w) _invalid_parameter_noinfo();
            array->insert(tmp, array, w, &key);
        }
    }
}

namespace SmartData {
template<class T> class Attribute : public IAttribute {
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
    T* GetAddress_0xC();
    int pad[6];
};
}

class CCParty {
public:
    int pad0[0x184 / 4];
    ECBase::ECDynArray<unsigned int> selectedIds;
    SmartData::Attribute<ECBase::ECDynArray<CCCreature*> > selectedCreatures;
    bool SetSelection(ECBase::ECDynArray<unsigned int>* ids, bool clearFirst);
};

static __forceinline unsigned int* At(std::vector<unsigned int>* v, unsigned int i)
{
    unsigned int* f = v->first;
    if (f != 0 && i < (unsigned)(v->last - f))
        return f + i;
    return &ECBase::ECDynArray<unsigned int>::s_default;
}

// FUNCTION: 0x00635630
bool CCParty::SetSelection(ECBase::ECDynArray<unsigned int>* ids, bool clearFirst)
{
    int cnt = ids->first == 0 ? 0 : (((int)ids->last - (int)ids->first) >> 2);
    if (cnt == 0)
        return false;
    unsigned int i;
    for (i = 0; i < ids->size(); i++) {
        if (g_clientExoApp->GetCreatureById((*ids)[i]) == 0)
            return false;
    }
    if (clearFirst) {
        selectedIds.FUN_005198D0(false);
        ((ECBase::ECDynArray<unsigned int>*)selectedCreatures.GetAddress_0xC())->Clear(false);
    }
    i = 0;
    if (i < ids->size()) {
        ECBase::ECDynArray<unsigned int>& sel = selectedIds;
        ECBase::ECDynArray<CCCreature*>* av = selectedCreatures.GetAddress_0xC();
        do {
            unsigned int* p = (unsigned int*)&(*ids)[i];
            if (((Core*)&sel)->VectorIndexOf<unsigned int>(p) == -1)
                sel.push_back(*p);
            CCCreature* creature = g_clientExoApp->GetCreatureById((*ids)[i]);
            ECBase::ECDynArray<CCCreature*>* selected = av;
            AppendUnique<CCCreature*>(selected, creature);
            i++;
        } while (i < ids->size());
    }
    selectedCreatures.NotifyObservers();
    return true;
}

