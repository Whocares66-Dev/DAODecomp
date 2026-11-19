class FilteredGroupedItemView;

namespace SmartData {
class ObserverNotification {
public:
    virtual ~ObserverNotification();
};

class IndexedPointerMemberLookup {};
class InternalStorage {};

template <class T, class L, class S, class N>
class Attribute;

class IAttribute {
public:
    virtual void FindMember() = 0;
    IAttribute(const unsigned int& v);
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(const unsigned int& valueRef);
    virtual void FindMember();
    virtual ~Attribute() {}
    unsigned int unk08;
    unsigned int value;
};

inline IAttribute::IAttribute(const unsigned int& v)
{
    Attribute<FilteredGroupedItemView*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<FilteredGroupedItemView*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = v;
    self->unk08 = 0;
}
}

// FUNCTION: 0x007293C0
template <>
SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const unsigned int& valueRef) : IAttribute(valueRef)
{
}
