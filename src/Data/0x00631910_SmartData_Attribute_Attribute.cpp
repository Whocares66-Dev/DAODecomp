namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad[4];
};
}
namespace Messages {
class Observable {
public:
    virtual ~Observable();
    int pad04;
};
}
namespace ECBase { template<class T> class ECDynArray {}; }
class ObjectIDArrayMemberLookup {};
namespace SmartData {
class InternalStorage {};
class ObserverNotification {};
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute() {}
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public std::vector<void*>, public Messages::Observable {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x00631910
template<>
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute() {}

