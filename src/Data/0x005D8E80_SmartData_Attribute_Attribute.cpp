#include "SmartData/IAttribute.h"
// Keep Observable's legacy vector separate from the standard vector in hash_map.
#define vector ObserverVector
#include "Messages/Observable.h"
#undef vector

namespace SmartData {
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification(int) {}
};

class Storage {
public:
    Storage(void* v) : vec(*static_cast<const std::vector<unsigned int>*>(v)) {}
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

// FUNCTION: 0x005D8E80
SmartData::Attribute::Attribute(void* value) : Storage(value), ObserverNotification((observers = 0, 0))
{
}


