class ChanterBoard;

namespace Messages {
class Observable {
public:
    virtual void vf00();
    ~Observable();
    int pad[4];
};
}

namespace SmartData {
class IAttribute {
public:
    virtual ~IAttribute() {}
};

class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x006EB1F0
template <>
SmartData::Attribute<ChanterBoard*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
