#include "Messages/Observable.h"
// IAttribute does not use its legacy hash_map dependency, whose vector
// definition conflicts with the verified Observable header.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"
#undef _HASH_MAP_



namespace std {
template <> class vector<unsigned int> {
public:
    vector(void* other);
    ~vector() throw();
    int pad[3];
};
}

namespace SmartData {
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification(Core::Vector*) {}
    virtual ~ObserverNotification();
};

class Storage {
public:
    Storage(void* v) : vec(v) {}
    std::vector<unsigned int> vec;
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

// FUNCTION: 0x00635240
SmartData::Attribute::Attribute(void* value) : Storage(value), ObserverNotification(observers = 0)
{
}






