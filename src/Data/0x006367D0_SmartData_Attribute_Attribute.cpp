// IAttribute does not use the legacy hash_map implementation here.
#define _HASH_MAP_
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"

class CCCreature;
namespace ECBase { template<class T> class ECDynArray; }
namespace SmartData {
class IndexedPointerMemberLookup;
class InternalStorage;
template<class Base>
class InitializedObservable : public Base {
public:
    InitializedObservable() { this->observers = 0; }
};

class ObserverNotification : public InitializedObservable<Messages::Observable> {};

class Storage {
public:
    Storage(void* v) : vec(*static_cast<std::vector<unsigned int>*>(v)) {}
    std::vector<unsigned int> vec;
};

template<class T, class Lookup, class StoragePolicy, class Notification>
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

// FUNCTION: 0x006367D0
template<>
SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : Storage(value)
{
}
