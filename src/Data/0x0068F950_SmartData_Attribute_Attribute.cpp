#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
namespace SmartData {
// These attribute constructors copy a three-pointer array before the observable base.
class AttributeValues {
public:
    AttributeValues(const AttributeValues& source);
    ~AttributeValues() throw();

private:
    unsigned int* first;
    unsigned int* last;
    unsigned int* limit;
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
    Storage(void* v) : vec(*(AttributeValues*)((char*)v + 0xc)) {}
    AttributeValues vec;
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


