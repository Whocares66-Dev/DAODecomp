class PartyTactics;

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
}

namespace Messages {
class Observable {
public:
    virtual void vf00();
    ~Observable();
    int pad04[3];
};
}

namespace SmartData {
class IAttribute {
public:
    virtual ~IAttribute() {}
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x006A4BC0
template <>
SmartData::Attribute<PartyTactics*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
