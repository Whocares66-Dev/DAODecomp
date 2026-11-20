namespace std {
template<class T> class vector {
public:
    vector(const vector& other);
    ~vector() throw();
    int pad[3];
};
}
class Response;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace Messages {
class Observable {
public:
    Observable() : observers(0) {}
    virtual ~Observable();
    virtual void AddObserver();
    int observers;
};
}
namespace SmartData {
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
};
class ObserverNotification : public Messages::Observable {};
class IndexedPointerMemberLookup {};
class InternalStorage {};
class Storage {
public:
    Storage(void* v) : vec(*(std::vector<unsigned int>*)((char*)v + 0xc)) {}
    std::vector<unsigned int> vec;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage, public ObserverNotification {
public:
    Attribute(void* value);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x0068F950
template<> SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : Storage(value) {}
