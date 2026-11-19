namespace SmartData {
class ObserverNotification {
public:
    ObserverNotification() {}
    virtual ~ObserverNotification();
};

class IAttribute {
public:
    IAttribute(void* v);
    virtual ~IAttribute();
};

class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(void* value);
    int unk08;
    int unk0C;
};

inline IAttribute::IAttribute(void* v)
{
    Attribute* self = (Attribute*)this;
    self->unk0C = *(int*)v;
    self->unk08 = 0;
}
}

// FUNCTION: 0x0074D3B0
SmartData::Attribute::Attribute(void* value) : IAttribute(value)
{
}
