class MapLocation;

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
    IAttribute(MapLocation* const& v);
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(T const& value);
    virtual ~Attribute();
    int unk08;
    T value;
};

inline IAttribute::IAttribute(MapLocation* const& v)
{
    Attribute<MapLocation*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<MapLocation*, PointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = v;
    self->unk08 = 0;
}
}

// FUNCTION: 0x007C5550
template <>
SmartData::Attribute<MapLocation*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(MapLocation* const& value) : IAttribute(value)
{
}
