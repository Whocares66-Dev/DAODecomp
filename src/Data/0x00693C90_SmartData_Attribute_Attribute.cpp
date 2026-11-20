namespace std {
template<class T> class vector {
public:
 vector(const vector&);
 void _Tidy() throw();
 ~vector() { _Tidy(); }
 int pad[3];
};
}
class Tutorial;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
class IAttribute {
public:
 IAttribute() {}
 virtual void FindMember() = 0;
 virtual ~IAttribute() {}
};
class InternalStorage {
public:
 int unk08;
 std::vector<unsigned int> value;
 InternalStorage(void* other) : value(*(std::vector<unsigned int>*)((char*)other + 12)) { unk08 = 0; }
};
class ObserverNotification : public InternalStorage {
public:
 ObserverNotification(void* other) : InternalStorage(other) {}
 virtual ~ObserverNotification() {}
};
template<class T> class IndexedPointerMemberLookup {};
template<class T, template<class> class L, class S, class N>
class Attribute : public IAttribute, public N {
public:
 Attribute(void* other);
 virtual void FindMember();
 virtual ~Attribute() {}
};
}
// FUNCTION: 0x00693C90
template<>
SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : ObserverNotification(other) {}


