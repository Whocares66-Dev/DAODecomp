#include "Messages/Observable.h"
// IAttribute does not use hash_map; its transitive vector conflicts with Observable's vector.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"
#undef _HASH_MAP_
namespace std {
template<> class vector<unsigned int> {
public:
    vector(const vector& other);
    ~vector() throw();
    int pad[3];
};
}
class Response;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
class InitializedObservable : public Messages::Observable {
public:
    InitializedObservable() { observers = 0; }
};
class ObserverNotification : public InitializedObservable {};
class IndexedPointerMemberLookup {};
class InternalStorage {};
class Storage {
public:
    Storage(void* v) : vec(*(std::vector<unsigned int>*)((char*)v + 0xc)) {}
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
// FUNCTION: 0x0068F950
template<> SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : Storage(value) {}



