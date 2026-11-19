namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {
public:
    virtual ~ObserverNotification();
};

class IAttribute {
public:
    IAttribute(const unsigned short& v);
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(const T& value);
    virtual ~Attribute();
    int unk08;
    T value;
};
}

inline SmartData::IAttribute::IAttribute(const unsigned short& v)
{
    SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* self =
        (SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)this;
    self->value = v;
    self->unk08 = 0;
}

// FUNCTION: 0x006EAFE0
template <>
SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const unsigned short& value) : IAttribute(value)
{
}
