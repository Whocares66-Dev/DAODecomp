class MapObject;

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
    IAttribute(void* src);
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(void* src);
    virtual ~Attribute();
    int unk08;
    int value;
};

inline IAttribute::IAttribute(void* src)
{
    Attribute<MapObject*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<MapObject*, PointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = *(int*)src;
    self->unk08 = 0;
}
}

// FUNCTION: 0x007004F0
template <>
SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* src) : IAttribute(src)
{
}
