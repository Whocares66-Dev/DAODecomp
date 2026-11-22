#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
class MapObject;

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {
public:
    ObserverNotification(void*) {}
    virtual ~ObserverNotification();
};

template <class T, class L, class S, class N>
class Attribute;

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(void* src);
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



    int unk08;
    int value;
    static void* Initialize(Attribute* self, void* src)
    {
        self->value = *(int*)src;
        self->unk08 = 0;
        return src;
    }
};

}

// FUNCTION: 0x007004F0
template <>
SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* src)
    : ObserverNotification(Initialize(this, src))
{
}
