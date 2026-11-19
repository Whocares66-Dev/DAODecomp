namespace Messages {
class Observable {
public:
    virtual ~Observable();
    virtual void AddObserver();
};
}

namespace SmartData {
class IAttribute {
public:
    IAttribute(void* value);
    virtual void FindMember(int id) = 0;
    virtual ~IAttribute() {}
};

class ObserverNotification : public Messages::Observable {
public:
};

class InternalStorage {};
class IndexedPointerMemberLookup {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(void* value);
    virtual void FindMember(int id);
    virtual ~Attribute();
    int unk8;
    T value;
};
}

class Inventory;

namespace SmartData {
inline IAttribute::IAttribute(void* value)
{
    Attribute<Inventory*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<Inventory*, IndexedPointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = *(Inventory**)value;
    self->unk8 = 0;
}
}

// FUNCTION: 0x006A4720
template <>
SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : IAttribute(value)
{
}
