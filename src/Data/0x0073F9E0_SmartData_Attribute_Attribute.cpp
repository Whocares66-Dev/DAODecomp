class Money {
public:
    int pad[1];
};

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};

class ObserverNotification {
public:
    virtual ~ObserverNotification();
};

template <class T, class L, class S, class N>
class Attribute;

class IAttribute {
public:
    IAttribute(Money* const& v);
    virtual void FindMember() = 0;
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(Money* const& v);
    virtual void vf00();
    virtual void FindMember();
    int unk08;
    T value;
};

inline IAttribute::IAttribute(Money* const& v)
{
    Attribute<Money*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<Money*, PointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = v;
    self->unk08 = 0;
}
}

// FUNCTION: 0x0073F9E0
template <>
SmartData::Attribute<Money*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(Money* const& v) : IAttribute(v)
{
}
