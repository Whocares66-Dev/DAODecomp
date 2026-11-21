namespace Messages {
class Observable {
public:
    Observable() : observers(0) {}
    virtual ~Observable();
    virtual void AddObserver();
    int observers;
};
}
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class __declspec(novtable) IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
};
class ObserverNotification : public Messages::Observable { public: ObserverNotification(double v) : value(v) {} volatile float value; };
class Storage {
public:
    Storage(float* v) : value(*v) {}
    float value;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(float* value);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x005DDB90
template<>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(float* value) : ObserverNotification(*value) {}

