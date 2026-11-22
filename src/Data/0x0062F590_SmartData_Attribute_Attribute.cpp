#include "SmartData/IAttribute.h"
namespace GUI {
class DragData {};
}

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {
public:
    ObserverNotification(int) {}
    virtual ~ObserverNotification();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(T const& value);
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
    T value;
    static int Initialize(Attribute* self, T const& v) {
        self->value = v;
        self->unk08 = 0;
        return 0;
    }
};
}

// FUNCTION: 0x0062F590
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value) : ObserverNotification(Initialize(this, value))
{
}
