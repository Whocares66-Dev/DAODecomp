#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
// IAttribute does not use hash_map; avoid its conflict with Observable's vector.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef _HASH_MAP_

inline SmartData::IAttribute::~IAttribute() {}

namespace SmartData {
class ObserverNotification : public Messages::Observable {
public:
};

class InternalStorage {
public:
    InternalStorage(void* value);
};
class IndexedPointerMemberLookup {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public InternalStorage, public ObserverNotification {
public:
    Attribute(void* value);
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
};
}

class Inventory;

inline SmartData::InternalStorage::InternalStorage(void* value)
{
    __assume(this != 0);
    Attribute<Inventory*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification>* self =
        &static_cast<Attribute<Inventory*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification>&>(*this);
    self->value = *(Inventory**)value;
    self->observers = 0;
}

// FUNCTION: 0x006A4720
template <>
SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : InternalStorage(value)
{
}
