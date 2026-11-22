#define _HASH_MAP_ // IAttribute needs no hash_map definitions in this translation unit.
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace ECBase { template<class T> class ECDynArray {}; }
namespace GUI { namespace GUIPaperdoll { class CharData; } }
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {
public:
 std::vector<unsigned int> value;
 InternalStorage(const std::vector<unsigned int>& other) : value(other) {}
};
class ObserverNotification : public Messages::Observable {
public:
 virtual ~ObserverNotification();
 ObserverNotification() : Messages::Observable((observers = 0, *this)) {}
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public S, public N {
public:
 virtual void* FindMember(unsigned int token);
 Attribute(const Attribute& other);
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
// FUNCTION: 0x007BCFB0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : SmartData::InternalStorage(other.value), SmartData::ObserverNotification() {}

