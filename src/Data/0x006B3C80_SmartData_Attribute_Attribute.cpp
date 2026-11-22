// IAttribute does not use hash_map; avoid its conflicting STL vector declaration.
#define _HASH_MAP_
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"

class CCreatureAttribute;
namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(const ECDynArray& other);
    ~ECDynArray() throw();
    int pad[3];
};
}
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification() : Messages::Observable(Initialize()) {}
    __forceinline Messages::Observable& Initialize() { observers = 0; return *this; }
};

class Storage {
public:
    Storage(void* v) : vec(*static_cast<const ECBase::ECDynArray<CCreatureAttribute*>*>(v)) {}
    ECBase::ECDynArray<CCreatureAttribute*> vec;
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

// FUNCTION: 0x006B3C80
template <>
SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : Storage(value)
{
}

