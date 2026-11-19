namespace GUI {
class DragData {};
}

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
    IAttribute(GUI::DragData* const& v);
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(T const& value);
    int unk08;
    T value;
};

inline IAttribute::IAttribute(GUI::DragData* const& v)
{
    Attribute<GUI::DragData*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<GUI::DragData*, PointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = v;
    self->unk08 = 0;
}
}

// FUNCTION: 0x0060C020
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value) : IAttribute(value)
{
}
