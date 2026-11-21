namespace Messages {
class Observable {
public:
    virtual ~Observable();
    int unk08, unk0C, unk10;
    Observable() { unk0C = 0; unk10 = 0; unk08 = 0; }
};
}
namespace SmartData {
class NoMemberLookup {};
class CustomStorage {};
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class ObserverNotification : public Messages::Observable { public: virtual ~ObserverNotification(); };
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public N {
public:
    Attribute(int unused);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x00735950
template<>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::Attribute(int unused) {}
