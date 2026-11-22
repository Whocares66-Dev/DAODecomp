#define _HASH_MAP_ // IAttribute does not use hash_map declarations here.
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace std {
template <class T>
class ECDynArray {
public:
    ECDynArray(void* other);
    ~ECDynArray() throw();
    int pad[3];
};
}

namespace ECBase { template<class T> class ECDynArray; }
namespace SmartData {
class NoMemberLookup;
class IndexedMemberLookup;
class InternalStorage;
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification(int) {}
};

class Storage {
public:
    Storage(void* v) : vec(v) {}
    std::ECDynArray<unsigned int> vec;
};

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage, public ObserverNotification {
public:
    Attribute(void* value);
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

// FUNCTION: 0x006B3E00
template<>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : Storage(value), ObserverNotification((observers = 0, 0))
{
}
