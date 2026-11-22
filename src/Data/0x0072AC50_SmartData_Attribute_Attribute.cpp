// Isolate the STL container pulled in by hash_map from the engine container.
#define vector library_vector
#include "SmartData/IAttribute.h"
#undef vector
#include "Messages/Observable.h"
namespace ECBase { template<class T> class ECDynArray {}; }
class ObjectIDArrayMemberLookup {};
namespace SmartData {
class InternalStorage {};
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification() {}
};
class Storage {
public:
    // Clear the observer slot before the notification base installs its vptr.
    Storage(const void* other, Core::Vector** observers) : value(*(const std::vector<unsigned int>*)((const char*)other + 12)) { *observers = 0; }
    std::vector<unsigned int> value;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage, public N {
public:
    Attribute(const Attribute& other);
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
// FUNCTION: 0x0072AC50
template<>
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : Storage(&other, &observers) {}
