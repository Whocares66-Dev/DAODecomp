#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {
public:
    ObserverNotification(int) {}
    virtual ~ObserverNotification() {}
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public N {
public:
    Attribute(void* other);
    static __forceinline int InitializeBase(Attribute* self, void* other) {
        ((IAttribute*)self)->IAttribute::IAttribute();
        int* p = (int*)self;
        p[3] = ((int*)other)[3];
        p[2] = 0;
        return 0;
    }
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

class MapObject;

// FUNCTION: 0x0072ABB0
template <>
SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other)
    : ObserverNotification(InitializeBase(this, other))
{
}



