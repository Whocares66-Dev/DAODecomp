class Backpack;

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
    IAttribute(void* valuePtr);
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(void* valuePtr);
    int unk08;
    T value;
};

inline IAttribute::IAttribute(void* valuePtr)
{
    Attribute<Backpack*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<Backpack*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = *(Backpack**)valuePtr;
    self->unk08 = 0;
}
}

// FUNCTION: 0x0073F7F0
template <>
SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* valuePtr) : IAttribute(valuePtr)
{
}
