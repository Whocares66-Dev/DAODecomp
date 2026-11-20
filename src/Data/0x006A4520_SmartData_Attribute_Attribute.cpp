class PortraitProperties;

namespace Messages {
class Observable {
public:
    Observable() : observers(0) {}
    virtual ~Observable();
    int observers;
};
}

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};

class ObserverNotification : public Messages::Observable {
public:
};

class IAttribute {
public:
    IAttribute(void* v);
    virtual void FindMember();
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(void* v);
    virtual void FindMember();
    virtual ~Attribute();
    T value;
};

inline IAttribute::IAttribute(void* v)
{
    Attribute<PortraitProperties*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<PortraitProperties*, PointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = *(PortraitProperties**)v;
}
}

// FUNCTION: 0x006A4520
template <>
SmartData::Attribute<PortraitProperties*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* v)
    : IAttribute(v)
{
}
