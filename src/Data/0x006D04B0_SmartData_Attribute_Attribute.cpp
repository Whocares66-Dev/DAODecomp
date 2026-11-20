namespace std {
template<class T> class vector {
public:
 vector(const vector&);
 ~vector();
 int pad[3];
};
}
namespace ECBase { template<class T> class ECDynArray {}; }
class SaveFileInfo;
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {
public:
 std::vector<unsigned int> value;
 InternalStorage(const std::vector<unsigned int>& other) : value(other) {}
};
class IAttribute {
public:
 virtual ~IAttribute();
};
class ObserverNotification {
public:
 int observers;
 ObserverNotification(int) {}
 virtual ~ObserverNotification() {}
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public S, public N {
public:
 Attribute(void* other);
 virtual ~Attribute() {}
};
}
// FUNCTION: 0x006D04B0
template<>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : InternalStorage(*(std::vector<unsigned int>*)((char*)other + 0xc)), ObserverNotification(observers = 0) {}




