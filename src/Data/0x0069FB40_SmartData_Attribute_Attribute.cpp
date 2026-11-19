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
        *(short*)((char*)p + 0xc) = *(short*)((char*)other + 0xc);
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

// FUNCTION: 0x0069FB40
template <>
SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other)
    : IAttribute(other)
{
}
