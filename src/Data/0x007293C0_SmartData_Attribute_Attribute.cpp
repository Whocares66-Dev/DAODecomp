#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
class FilteredGroupedItemView;

namespace SmartData {
class ObserverNotification {
public:
    virtual ~ObserverNotification();
};

class IndexedPointerMemberLookup {};
class InternalStorage {
public:
    inline InternalStorage(IAttribute* owner, const unsigned int& v);
};

template <class T, class L, class S, class N>
class Attribute;

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public InternalStorage, public ObserverNotification {
public:
    Attribute(const unsigned int& valueRef);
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
    virtual ~Attribute() {}
    unsigned int unk08;
    unsigned int value;
};

inline InternalStorage::InternalStorage(IAttribute* owner, const unsigned int& v)
{
    Attribute<FilteredGroupedItemView*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<FilteredGroupedItemView*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification>*)owner;
    self->value = v;
    self->unk08 = 0;
}
}

// FUNCTION: 0x007293C0
template <>
SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const unsigned int& valueRef) : InternalStorage(this, valueRef)
{
}
