#include "SmartData/IAttribute.h"
#include <vector>
class PRCOffer;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage { public:
 InternalStorage(void* other) { ((std::vector<unsigned int>*)((char*)this + 4))->vector::vector(*(std::vector<unsigned int>*)((char*)other + 12)); *(int*)((char*)this + 0) = 0; }
};
class ObserverNotification { public: ObserverNotification() {} virtual ~ObserverNotification() {} };
template<class T, class L, class S, class N> class Attribute : public IAttribute, public S, public N { public:
 Attribute(void* other); virtual void* FindMember(unsigned int token); virtual ~Attribute() {}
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
// FUNCTION: 0x004AF6A0
template<> SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : IAttribute(), InternalStorage(other) {}
