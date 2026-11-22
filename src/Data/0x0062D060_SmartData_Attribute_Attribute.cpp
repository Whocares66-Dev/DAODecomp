// IAttribute uses no hash_map declarations; avoid its unused STL dependency,
// which conflicts with Observable's verified vector declaration.
#define _HASH_MAP_
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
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
    ObserverNotification(Core::Vector* initialObservers) {}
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
};
}

// FUNCTION: 0x0062D060
SmartData::Attribute::Attribute(void* value) : Storage(value), ObserverNotification(observers = 0)
{
}




