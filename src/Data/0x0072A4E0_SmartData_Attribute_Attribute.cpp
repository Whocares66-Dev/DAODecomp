class CCCreature;

namespace SmartData {
class ObserverNotification {
public:
    virtual ~ObserverNotification();
};

class NoMemberLookup {};
class InternalStorage {};

template <class T, class L, class S, class N>
class Attribute;

class IAttribute {
public:
    IAttribute(void* v);
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(void* valueRef);
    int unk08;
    T value;
};

inline IAttribute::IAttribute(void* v)
{
    Attribute<CCCreature*, NoMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<CCCreature*, NoMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = *(CCCreature**)v;
    self->unk08 = 0;
}
}

// FUNCTION: 0x0072A4E0
template <>
SmartData::Attribute<CCCreature*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* valueRef) : IAttribute(valueRef)
{
}
