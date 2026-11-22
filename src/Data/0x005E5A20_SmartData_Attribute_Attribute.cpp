#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// Observable.h supplies its own one-parameter vector for observer storage.
#define std ObservableContainers
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef std
namespace ECBase {

template<class T> class ECDynArray {
public:
    ECDynArray(const ECDynArray&);
    ~ECDynArray();
    int pad[3];
};
}
namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverStorageInit {
protected:
    ObserverStorageInit(Core::Vector*& storage) { storage = 0; }
};
class ObserverNotification : public Messages::Observable, private ObserverStorageInit {
public:
    ObserverNotification() : ObserverStorageInit(observers) {}
};
template<class T> class Storage {
public:
    Storage(const T& v) : value(v) {}
    T value;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage<T>, public ObserverNotification {
public:
    Attribute(const Attribute& other);
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
};
}
// FUNCTION: 0x005E5A20
template<>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : Storage(other.value) {}
