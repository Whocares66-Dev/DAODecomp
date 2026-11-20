class PartyTactics {};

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
    IAttribute(PartyTactics* const& v);
    virtual void FindMember() = 0;
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(PartyTactics* const& v);
    virtual void FindMember();
    virtual ~Attribute();
    int unk08;
    PartyTactics* value;
};

inline IAttribute::IAttribute(PartyTactics* const& v)
{
    Attribute<PartyTactics*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<PartyTactics*, PointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = v;
    self->unk08 = 0;
}
}

// FUNCTION: 0x006A47F0
template <>
SmartData::Attribute<PartyTactics*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(PartyTactics* const& v) : IAttribute(v)
{
}
