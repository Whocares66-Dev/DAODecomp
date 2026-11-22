#define _HASH_MAP_ // IAttribute's declarations do not require the STL hash container.
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"

class CodexGroup;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class InitializedObservable : public Messages::Observable {
public:
 InitializedObservable() { observers = 0; }
};
class ObserverNotification : public InitializedObservable {
public:
 ObserverNotification() {}
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public std::vector<unsigned int>, public ObserverNotification {
public:
 Attribute(void* other);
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
// FUNCTION: 0x006F6CA0
template<>
SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : std::vector<unsigned int>(*(std::vector<unsigned int>*)((char*)other + 12)) {}
