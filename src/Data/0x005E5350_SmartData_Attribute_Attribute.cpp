#include "SmartData/IAttribute.h"
#define vector ObserverVector
#include "Messages/Observable.h"
#undef vector
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};

class InitializedObservable : public Messages::Observable {
public:
    InitializedObservable() { observers = 0; }
};
class ObserverNotification : public InitializedObservable {
public:

    virtual ~ObserverNotification();
};
template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(const Attribute* __restrict other);
    virtual ~Attribute();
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    T value;
};
}
// FUNCTION: 0x005E5350
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute* __restrict other)
    : ObserverNotification(), value(other->value)
{
}
