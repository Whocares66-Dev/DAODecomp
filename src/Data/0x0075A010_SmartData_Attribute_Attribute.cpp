class Ability;

namespace SmartData {
class ObserverNotification {
public:
    virtual ~ObserverNotification();
};

class PointerMemberLookup {};
class InternalStorage {};

template <class T, class L, class S, class N>
class Attribute;

class IAttribute {
public:
    IAttribute(const void* v);
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(const void* value);
    int unk8;
    int unkC;
};

inline IAttribute::IAttribute(const void* v)
{
    Attribute<Ability*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<Ability*, PointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->unkC = *(const int*)v;
    self->unk8 = 0;
}
}

class Ability;

// FUNCTION: 0x0075A010
template <>
SmartData::Attribute<Ability*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const void* value) : IAttribute(value)
{
}
