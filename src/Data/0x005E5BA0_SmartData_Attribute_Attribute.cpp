namespace Messages { class Observable { public: Observable() : unk04(0) {} virtual ~Observable() {} int unk04; }; }
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; class IndexedMemberLookup {};
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute() {} };
class ObserverNotification : public Messages::Observable { public: ObserverNotification() {} virtual ~ObserverNotification() {} };
template<class T, class L=NoMemberLookup, class S=InternalStorage, class N=ObserverNotification> class Attribute;
}
namespace ECBase {
template<class T> class ECDynArray { public: ECDynArray(const ECDynArray&); ~ECDynArray(); int pad[4]; };
}

namespace SmartData {
template<class T, class L, class S, class N> class Attribute : public IAttribute, public T, public N {
public: Attribute(const Attribute& other); virtual void FindMember(); virtual ~Attribute();
};
}
// FUNCTION: 0x005E5BA0
template<> SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : ECBase::ECDynArray<SmartData::Attribute<int> >(*(const ECBase::ECDynArray<SmartData::Attribute<int> >*)((const char*)&other + 12)) {}


