#include "Messages/Observable.h"
// No hash containers are used in this translation unit.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"
class PortraitProperties;

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};

class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification(void*) {}
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(void* v);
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    T value;
    static void* InitializeValue(IAttribute* base, void* v) {
        Attribute* self = (Attribute*)base;
        self->value = *(T*)v;
        self->observers = 0;
        return base;
    }
};
}

// FUNCTION: 0x006A4520
template <>
SmartData::Attribute<PortraitProperties*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* v)
    : ObserverNotification(InitializeValue(this, v))
{
}
