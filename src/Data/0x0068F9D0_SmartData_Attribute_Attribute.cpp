#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
// IAttribute has no hash_map declarations; avoid its unused legacy STL dependency.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef _HASH_MAP_

class Response;
namespace ECBase { template<class T> class ECDynArray; }
namespace SmartData {
class IndexedPointerMemberLookup;
class InternalStorage;
class InitializedObservable : public Messages::Observable {
protected:
    InitializedObservable() { observers = 0; }
};
class ObserverNotification : public InitializedObservable {};

class Storage {
public:
    Storage(void* v) : vec(*static_cast<const std::vector<unsigned int>*>(v)) {}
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

// FUNCTION: 0x0068F9D0
template<>
SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : Storage(value)
{
}
