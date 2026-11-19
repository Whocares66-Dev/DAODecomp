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

class PortraitProperties;

class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
    int pad[1];
};
}

// FUNCTION: 0x006A48D0
SmartData::Attribute::~Attribute()
{
}
