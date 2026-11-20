namespace Messages {
class Observable {
public:
    Observable() : unk04(0) {}
    virtual ~Observable();
    int unk04;
};
}
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class IAttribute { public: virtual ~IAttribute(); };
class ObserverNotification : public Messages::Observable {
public:
    virtual ~ObserverNotification();
};
template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(const Attribute* __restrict other);
    virtual ~Attribute();
    T value;
};
}
// FUNCTION: 0x005E5350
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute* __restrict other)
    : value(other->value)
{
}
