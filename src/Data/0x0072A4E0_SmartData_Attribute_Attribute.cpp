#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
class CCCreature;

namespace SmartData {
class ObserverNotification {
public:
    ObserverNotification(void*) {}
    virtual ~ObserverNotification();
};

class NoMemberLookup {};
class InternalStorage {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(void* valueRef);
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
    __forceinline void* InitializeValue(void* valueRef)
    {
        value = *(T*)valueRef;
        unk08 = 0;
        return valueRef;
    }
    int unk08;
    T value;
};
}

// FUNCTION: 0x0072A4E0
template <>
SmartData::Attribute<CCCreature*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* valueRef)
    : ObserverNotification(InitializeValue(valueRef))
{
}

