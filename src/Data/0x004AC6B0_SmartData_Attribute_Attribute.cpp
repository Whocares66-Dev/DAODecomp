// IAttribute does not use hash_map; avoid its incompatible STL vector declaration.
#define _HASH_MAP_
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"

namespace SmartData {
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification() : Messages::Observable() {}
};

class Storage {
public:
    Storage(void* v, Messages::Observable* notification) : vec(*static_cast<std::vector<unsigned int>*>(v)) { notification->observers = 0; }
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
    virtual void vf48();
};
}

// FUNCTION: 0x004AC6B0
SmartData::Attribute::Attribute(void* value) : Storage(value, this)
{
}
