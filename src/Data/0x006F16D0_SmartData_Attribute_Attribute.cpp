#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
// IAttribute does not use its legacy hash_map dependency, which conflicts
// with the vector declaration supplied by Observable.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef _HASH_MAP_

namespace std {
template <class T>
class ECDynArray {
public:
    ECDynArray(void* other);
    ~ECDynArray() throw();
    int pad[3];
};
}

namespace SmartData {
class ObserverNotification : public Messages::Observable {
public:
    static Messages::Observable& Initialize(Messages::Observable* observable) {
        observable->observers = 0;
        return *observable;
    }
    ObserverNotification() : Messages::Observable(Initialize(this)) {}
};

class Storage {
public:
    Storage(void* v) : vec(v) {}
    std::ECDynArray<unsigned int> vec;
};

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
    virtual void* GetOwner();
    virtual void RefreshData();
};
}

// FUNCTION: 0x006F16D0
SmartData::Attribute::Attribute(void* value) : Storage(value)
{
}

