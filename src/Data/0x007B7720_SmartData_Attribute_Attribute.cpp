namespace Messages { class Observable { public: Observable(): unk04(0) {} virtual ~Observable(); int unk04; }; }
namespace SmartData {
class IndexedMemberLookup {}; class InternalStorage {}; class NoMemberLookup {};
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute() {} };
class ObserverNotification : public Messages::Observable {};
template<class T,class L,class S,class N> class Attribute;
}
namespace ECBase { template<class T> class ECDynArray {}; }
namespace std { template<class T> class vector { public: vector(const vector&); ~vector(); int pad[4]; }; }

namespace SmartData {
template<class T,class L,class S,class N>
class Attribute : public IAttribute, public std::vector<Attribute<float,NoMemberLookup,InternalStorage,ObserverNotification> >, public ObserverNotification {
public:
 Attribute(void*);
 virtual void FindMember(); virtual ~Attribute();
};
}
// FUNCTION: 0x007B7720
template<> SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute(void* other)
: std::vector<Attribute<float,NoMemberLookup,InternalStorage,ObserverNotification> >(*(std::vector<Attribute<float,NoMemberLookup,InternalStorage,ObserverNotification> >*)((char*)other + 12)) {}




