namespace Messages { class Observable { public: virtual ~Observable() throw() {} }; }
namespace SmartData { class NoMemberLookup {}; class IndexedMemberLookup {}; class InternalStorage; class ObserverNotification; template<class T,class L,class S,class N> class Attribute; }
namespace ECBase { template<class T> class ECDynArray { public: ECDynArray(const ECDynArray&); ~ECDynArray(); int pad[3]; }; }
namespace SmartData {
class IAttribute { public: IAttribute() {} virtual ~IAttribute() {} };
class InternalStorage { public: int unk08; ECBase::ECDynArray<Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> > value; __forceinline InternalStorage(const ECBase::ECDynArray<Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> >& other) : value(other) { unk08 = 0; } };
class ObserverNotification : public InternalStorage, public Messages::Observable { public: __forceinline ObserverNotification(const ECBase::ECDynArray<Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> >& other) : InternalStorage(other) {} };
template<class T,class L,class S,class N> class Attribute : public IAttribute, public ObserverNotification { public: Attribute(const Attribute& other); };
}
// FUNCTION: 0x007218C0
template<> SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute(const Attribute& other) : IAttribute(), ObserverNotification(other.value) {}


