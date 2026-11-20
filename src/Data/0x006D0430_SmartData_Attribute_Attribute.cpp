namespace std {
template<class T> class vector {
public:
    vector(const vector&);
    ~vector();
    int pad[4];
};
}
class HeroInfo;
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
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification : public Messages::Observable {};
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
};
class Storage {
public:
    Storage(void* p) : value(*(std::vector<unsigned int>*)p) {}
    std::vector<unsigned int> value;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage, public ObserverNotification {
public:
    Attribute(void* other);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x006D0430
template<> SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other)
    : Storage((char*)other + 0xc)
{
}
