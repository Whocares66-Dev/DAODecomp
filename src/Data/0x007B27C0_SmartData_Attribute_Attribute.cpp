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
        ((unsigned char*)p)[0xc] = ((unsigned char*)other)[0xc];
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

// FUNCTION: 0x007B27C0
template <>
SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other)
    : IAttribute(other)
{
}
