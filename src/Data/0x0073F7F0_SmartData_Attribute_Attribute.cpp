#include "SmartData/IAttribute.h"
class Backpack;

namespace SmartData {
class ObserverNotification {
public:
    ObserverNotification(int) {}
    virtual ~ObserverNotification();
};
class IndexedPointerMemberLookup {};
class InternalStorage {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(void* valuePtr);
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
    int unk08;
    T value;
};
}

// FUNCTION: 0x0073F7F0
template <>
SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* valuePtr) : ObserverNotification((value = *(Backpack**)valuePtr, unk08 = 0))
{
}



