#include "SmartData/IAttribute.h"
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {
public:
    ObserverNotification() {}
    virtual ~ObserverNotification() {}
};
class AttributeCopyState {
public:
    AttributeCopyState(void* owner, void* other) {
        int* p = (int*)owner;
        p[3] = ((int*)other)[3];
        p[2] = 0;
    }
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, private AttributeCopyState, public N {
public:
    Attribute(void* other);
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute() {}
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
};
}

// FUNCTION: 0x0072AB80
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other)
    : AttributeCopyState(this, other)
{
}
