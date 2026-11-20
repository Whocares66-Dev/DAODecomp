namespace std {
template<class T> class vector {
public:
    vector(const vector&);
    ~vector();
    int pad[3];
};
}
class CCCreature;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
template<class T> class IndexedPointerMemberLookup {};
template<class T> class InternalStorage {
public:
    int unk00;
    std::vector<unsigned int> value;
    InternalStorage(const std::vector<unsigned int>& other) : value(other) { unk00 = 0; }
};
class IAttribute { public: virtual ~IAttribute() {} };
class ObserverNotification {
public:
    virtual ~ObserverNotification() {}
};
template<class T, template<class> class L, template<class> class S, class N>
class Attribute : public IAttribute, public S<T>, public N {
public:
    Attribute(void* other);
};
}
// FUNCTION: 0x0072ACD0
template<>
SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : InternalStorage<ECBase::ECDynArray<CCCreature*> >(*(std::vector<unsigned int>*)((char*)other + 12)) {}

