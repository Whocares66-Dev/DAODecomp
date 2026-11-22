#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class AttributeCopyState {
public:
    AttributeCopyState(void* owner, void* other) {
        int* p = (int*)owner;
        ((unsigned char*)p)[0xc] = ((unsigned char*)other)[0xc];
        p[2] = 0;
    }
};
class ObserverNotification : private AttributeCopyState {
public:
    ObserverNotification(void* owner, void* other) : AttributeCopyState(owner, other) {}
    virtual ~ObserverNotification() {}
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public N {
public:
    Attribute(void* other);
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
    virtual void vf48();
    virtual ~Attribute() {}
};
}

// FUNCTION: 0x0048D160
template <>
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other)
    : ObserverNotification(this, other)
{
}


