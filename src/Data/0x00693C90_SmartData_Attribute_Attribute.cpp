#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include <vector>
class Tutorial;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
class InternalStorage {
public:
 int unk08;
 std::vector<unsigned int> value;
 InternalStorage(void* other) : value(*(std::vector<unsigned int>*)((char*)other + 12)) { unk08 = 0; }
};
class ObserverNotification : public InternalStorage {
public:
 ObserverNotification(void* other) : InternalStorage(other) {}
 virtual ~ObserverNotification() {}
};
template<class T> class IndexedPointerMemberLookup {};
template<class T, template<class> class L, class S, class N>
class Attribute : public IAttribute, public N {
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
// FUNCTION: 0x00693C90
template<>
SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : ObserverNotification(other) {}


