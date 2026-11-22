#include "SmartData/IAttribute.h"
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) { return i < this->size() ? std::vector<T>::operator[](i) : s_default; }
};
}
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
    int unk4, unk8;
    T value;
    T& Get();
    virtual void SetValue(const T&);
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
    int unk4, unk8;
    int value;
    __declspec(noinline) int Get() const { return value; }
    virtual void SetValue(int);
};
}
class PartyMemberApproval {
public:
    int pad0[0x58/4];
    SmartData::Attribute<int> objectId;
    SmartData::Attribute<int> approval;
};
class CCParty {
public:
    int pad0[0x300/4];
    SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval*> > approval;
    void ModifyFollowerApproval(int param_1, int param_2);
};
// FUNCTION: 0x006311A0
void CCParty::ModifyFollowerApproval(int param_1, int param_2)
{
    SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval*> >* ap = &approval;
    ECBase::ECDynArray<PartyMemberApproval*>* arr = &ap->Get();
    const unsigned count = arr->size();
    for (unsigned i = 0; i < count; i++) {
        PartyMemberApproval* m = (*arr)[i];
        if (m != 0 && m->objectId.Get() == param_1) {
#define APPX (m->approval.Get() + param_2)
#define APPM (APPX > -100 ? APPX : -100)
            int v = APPM < 100 ? APPM : 100;
            m->approval.SetValue(v);
            break;
        }
    }
    ap->NotifyObservers();
}

