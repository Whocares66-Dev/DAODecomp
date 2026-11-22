#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include <vector>
class CCObject;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {

class IndexedPointerMemberLookup {};
class InternalStorage {
public:
 int unk04;
 std::vector<unsigned int> ids;
 InternalStorage(void* o) : ids(*(std::vector<unsigned int>*)((char*)o + 12)) { unk04 = 0; }
};
class ObserverNotification : public InternalStorage {
public:
 ObserverNotification(void* o) : InternalStorage(o) {}
 virtual ~ObserverNotification() {}
};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public N {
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
// FUNCTION: 0x006F6D20
template<> SmartData::Attribute<ECBase::ECDynArray<CCObject*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : SmartData::ObserverNotification(other) {}


