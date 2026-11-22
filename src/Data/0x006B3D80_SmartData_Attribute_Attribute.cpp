#define _HASH_MAP_ // IAttribute does not use hash_map declarations here.
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"

namespace SmartData {
class ObserverNotification : public Messages::Observable {
public:
    // The argument initializes the observer list before installing this base vtable.
    ObserverNotification(Core::Vector* initialObservers) {}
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
    virtual void* GetOwner();
    virtual void RefreshData();
};
}

// FUNCTION: 0x006B3D80
SmartData::Attribute::Attribute(void* value) : Storage(value), ObserverNotification(observers = 0)
{
}




