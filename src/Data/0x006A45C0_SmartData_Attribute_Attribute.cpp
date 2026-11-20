class CCCreatureStats;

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
    IAttribute(CCCreatureStats* const& v);
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(T const& value);
    int unk08;
    T value;
};

inline IAttribute::IAttribute(CCCreatureStats* const& v)
{
    Attribute<CCCreatureStats*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<CCCreatureStats*, PointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = v;
    self->unk08 = 0;
}
}

// FUNCTION: 0x006A45C0
template <>
SmartData::Attribute<CCCreatureStats*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(CCCreatureStats* const& value) : IAttribute(value)
{
}
