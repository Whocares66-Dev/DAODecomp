#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace GUI {
class DragData {};
}

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {
public:
    virtual ~ObserverNotification();
};

class __declspec(novtable) AttributeBase : public IAttribute {
public:
    AttributeBase(GUI::DragData* const& v);
};

template <class T, class L, class S, class N>
class Attribute : public AttributeBase, public ObserverNotification {
public:
    Attribute(T const& value);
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
    virtual void vf48();
    int unk08;
    T value;
};

inline AttributeBase::AttributeBase(GUI::DragData* const& v)
{
    Attribute<GUI::DragData*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<GUI::DragData*, PointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = v;
    self->unk08 = 0;
}
}

// FUNCTION: 0x004A9730
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value) : AttributeBase(value)
{
}


