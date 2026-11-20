namespace std {
class wstring {
public:
    wstring(const wstring&);
    ~wstring();
    int pad[7];
};
}
namespace ECBase { class ECString {}; }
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
class NoMemberLookup {};
class InternalStorage {};
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
};
class ObserverNotification : public Messages::Observable {};
class Storage {
public:
    Storage(void* v) : value(*(std::wstring*)v) {}
    std::wstring value;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage, public ObserverNotification {
public:
    Attribute(void* value);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x00403280
template<>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : Storage(value) {}
