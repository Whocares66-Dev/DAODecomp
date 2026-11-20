namespace std { template<class T> class vector { public: vector(const vector&); ~vector(); int pad[3]; }; }
class PRCOffer;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage { public:
 InternalStorage(void* other) { ((std::vector<unsigned int>*)((char*)this + 4))->vector::vector(*(std::vector<unsigned int>*)((char*)other + 12)); *(int*)((char*)this + 0) = 0; }
};
class ObserverNotification { public: ObserverNotification() {} virtual ~ObserverNotification() {} };
class IAttribute { public: IAttribute() {} virtual void FindMember(); virtual ~IAttribute(); };
template<class T, class L, class S, class N> class Attribute : public IAttribute, public S, public N { public:
 Attribute(void* other); virtual void FindMember(); virtual ~Attribute() {}
};
}
// FUNCTION: 0x004AF6A0
template<> SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : IAttribute(), InternalStorage(other) {}

