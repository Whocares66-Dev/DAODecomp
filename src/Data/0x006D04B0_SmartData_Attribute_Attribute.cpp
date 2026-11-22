#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace ECBase { template<class T> class ECDynArray {}; }
class SaveFileInfo;
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {
public:
 std::vector<unsigned int> value;
 InternalStorage(const std::vector<unsigned int>& other) : value(other) {}
};
class ObserverNotification {
public:
 int observers;
 ObserverNotification(int) {}
 virtual ~ObserverNotification() {}
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public S, public N {
public:
 Attribute(void* other);
    virtual void* FindMember(unsigned int token);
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

 virtual ~Attribute() {}
};
}
// FUNCTION: 0x006D04B0
template<>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : InternalStorage(*(std::vector<unsigned int>*)((char*)other + 0xc)), ObserverNotification(observers = 0) {}




