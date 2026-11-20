namespace std {
template<class T> class vector {
public:
    vector(const vector&);
    ~vector();
    int pad[4];
};
}
class ArmyInfo;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace Messages { class Observable { public: Observable() : unk04(0) {} virtual ~Observable() {} int unk04; }; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute() {} };
class ObserverNotification : public Messages::Observable {};
class IndexedPointerMemberLookup {};
class InternalStorage { public: std::vector<unsigned int> value; InternalStorage(const std::vector<unsigned int>& other) : value(other) {} };
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public S, public N {
public:
    Attribute(void* other);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x006FD8E0
template<>
SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : InternalStorage(*(std::vector<unsigned int>*)((char*)other + 0xc)) {}


