#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <intrin.h>
// Use the VC8 standard string supplied by the verified header.
#define STDWSTRING_H
namespace std {
template<> wstring& wstring::operator=(const wstring&);
}
#include <LocString.h>

namespace SmartData {
template<class T> class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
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
    int unk4;
    int unk8;
    T value;
    T& Get();
};
template<> class Attribute<int> : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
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
    int unk4;
    int unk8;
    int value;
    __declspec(noinline) int Get() const { return value; }
};
}

class PartyMemberApproval {
public:
    int pad0[0x58/4];
    SmartData::Attribute<int> objectId;
    int pad68[0x10/4];
    SmartData::Attribute<LocString> desc;
};

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class CCParty {
public:
    int pad0[0x300/4];
    SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval*> > approval;
    void ForScript_SetFollowerApprovalDescription(int id, LocString* src);
};

// FUNCTION: 0x00631290
void CCParty::ForScript_SetFollowerApprovalDescription(int id, LocString* src)
{
    typedef ECBase::ECDynArray<PartyMemberApproval*> Arr;
    SmartData::Attribute<Arr>* self = &approval;
    Arr* arr = &self->Get();
    const unsigned count = arr->size();
    for (unsigned i = 0; i < count; ++i) {
        if ((*arr)[i] && (*arr)[i]->objectId.Get() == id) {
            src->CopyTo(&(*arr)[i]->desc.Get());
            break;
        }
    }
    self->NotifyObservers();
}
