namespace std {
template<class T> class vector {
public:
    vector(const vector&);
    ~vector();
    int pad[3];
};
}
namespace ECBase { template<class T> class ECDynArray {}; }
class ObjectIDArrayMemberLookup {};
namespace SmartData {
class InternalStorage {};
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
};
}
namespace Messages {
class Observable {
public:
    Observable() : observers(0) {}
    virtual ~Observable();
    int observers;
};
}
namespace SmartData {
class ObserverNotification : public Messages::Observable {};
class Storage {
public:
    Storage(const void* other) : value(*(const std::vector<unsigned int>*)((const char*)other + 12)) {}
    std::vector<unsigned int> value;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage, public N {
public:
    Attribute(const Attribute& other);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x0072AC50
template<>
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : Storage(&other) {}


