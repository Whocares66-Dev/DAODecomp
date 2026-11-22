#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace GUI {
class DragData {};
}

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {
public:
    ObserverNotification(IAttribute*) {}
    virtual ~ObserverNotification();
};

template <class T, class L, class S, class N>
class Attribute;

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(T const& value);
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

    int unk08;
    T value;
};

inline IAttribute* InitializeAttribute(IAttribute* owner, GUI::DragData* const& v)
{
    Attribute<GUI::DragData*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<GUI::DragData*, PointerMemberLookup, InternalStorage, ObserverNotification>*)owner;
    self->value = v;
    self->unk08 = 0;
    return owner;
}
}

// FUNCTION: 0x006A4650
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value) : ObserverNotification(InitializeAttribute(this, value))
{
}
