namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {
public:
    ObserverNotification() {}
    virtual ~ObserverNotification() {}
};
class IAttribute {
public:
    IAttribute(void* other) {
        int* p = (int*)this;
        p[3] = ((int*)other)[3];
        p[2] = 0;
    }
    virtual void FindMember();
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public N {
public:
    Attribute(void* other);
    virtual void FindMember();
    virtual ~Attribute() {}
};
}

// FUNCTION: 0x00689AD0
template <>
SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other)
    : IAttribute(other)
{
}
