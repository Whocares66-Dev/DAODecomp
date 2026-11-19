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

class NoMemberLookup {};
class CustomStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x00735990
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::~Attribute()
{
}
