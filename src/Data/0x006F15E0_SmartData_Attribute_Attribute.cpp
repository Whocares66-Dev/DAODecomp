// The observable header's ancillary vector has a different layout from storage.
#define vector ObserverVector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef vector
// IAttribute does not use the implementation of hash_map.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef _HASH_MAP_

namespace std {
template <class T>
class vector {
public:
    vector(void* other);
    ~vector() throw();
    int pad[3];
};
}

class ChanterEntry;
namespace ECBase { template<class T> class ECDynArray; }

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification() : Messages::Observable((observers = 0, *this)) {}
};

class Storage {
public:
    Storage(void* v) : vec(v) {}
    std::vector<unsigned int> vec;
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

// FUNCTION: 0x006F15E0
template<>
SmartData::Attribute<ECBase::ECDynArray<ChanterEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : Storage(value)
{
}


