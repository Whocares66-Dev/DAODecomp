namespace std {
template<class T> class vector {
public:
 vector(const vector&);
 ~vector();
 int pad[4];
};
}
class CCObject;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
class IAttribute { public: virtual ~IAttribute() {} };

class IndexedPointerMemberLookup {};
class InternalStorage {
public:
 int unk04;
 std::vector<unsigned int> ids;
 InternalStorage(void* o) : ids(*(std::vector<unsigned int>*)((char*)o + 12)) { unk04 = 0; }
};
class ObserverNotification : public InternalStorage {
public:
 ObserverNotification(void* o) : InternalStorage(o) {}
 virtual ~ObserverNotification() {}
};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public N {
public:
 Attribute(void* other);
 virtual ~Attribute() {}
};
}
// FUNCTION: 0x006F6D20
template<> SmartData::Attribute<ECBase::ECDynArray<CCObject*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : SmartData::ObserverNotification(other) {}


