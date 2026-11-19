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
    IAttribute(const int& v);
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(const int& v);
    virtual void Set(int value);
    int Get();
    int unk08;
    int value;
};

inline IAttribute::IAttribute(const int& v)
{
    Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = v;
    self->unk08 = 0;
}
}

// FUNCTION: 0x00403510
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const int& v) : IAttribute(v)
{
}
