extern "C" void __cdecl _invalid_parameter_noinfo();
#include <intrin.h>
#include <LocString.h>

namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual ~IAttribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, IAttribute*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual unsigned int GetMemberId(void*);
    virtual void GetMemberName();
    virtual void vf20();
    virtual void NotifyObservers();
};
template<class T> class Attribute : public IAttribute {
public:
    int unk4;
    int unk8;
    T value;
    T& Get();
};
template<> class Attribute<int> : public IAttribute {
public:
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

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    __forceinline unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
};
}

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
