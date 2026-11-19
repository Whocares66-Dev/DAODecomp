namespace Messages {
class Observable {
public:
    virtual ~Observable();
};
}

namespace SmartData {
class IAttribute {
public:
    virtual ~IAttribute() {}
};

class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x006A4A60
SmartData::Attribute::~Attribute()
{
}
