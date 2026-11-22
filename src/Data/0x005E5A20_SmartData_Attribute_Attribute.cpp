#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

template<class T> class ECDynArray {
public:
    ECDynArray(const ECDynArray&);
    ~ECDynArray();
    int pad[3];
};
}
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
class IndexedMemberLookup {};
class InternalStorage {};
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
};
class ObserverNotification : public Messages::Observable {};
template<class T> class Storage {
public:
    Storage(const T& v) : value(v) {}
    T value;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage<T>, public ObserverNotification {
public:
    Attribute(const Attribute& other);
    virtual void FindMember();
    virtual ~Attribute();
};
}
// FUNCTION: 0x005E5A20
template<>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : Storage(other.value) {}
