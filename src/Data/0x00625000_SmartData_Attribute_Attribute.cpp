namespace std {
template<class T> class vector {
public:
    vector(const vector& other);
    ~vector() throw();
    int pad[3];
};
}
namespace ECBase { template<class T> class ECDynArray {}; }
namespace GUI { class GUIScreenshotInfo; }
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
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
};
class ObserverNotification : public Messages::Observable {};
class Storage {
public:
    Storage(void* other) : vec(*(std::vector<unsigned int>*)((char*)other + 0xc)) {}
    std::vector<unsigned int> vec;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage, public ObserverNotification {
public:
    Attribute(void* other);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x00625000
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : Storage(other) {}

