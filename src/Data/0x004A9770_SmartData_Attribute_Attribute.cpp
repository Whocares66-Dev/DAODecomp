namespace Messages {
class Observable {
public:
    virtual ~Observable();
    int pad04;
};
}

namespace SmartData {
class IAttribute {
public:
    virtual ~IAttribute() {}
};

class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x004A9770
template <>
SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
