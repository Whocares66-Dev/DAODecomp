// Keep the library containers pulled in by IAttribute separate from the
// binary-compatible vector declared by Observable.
#define vector msvc_vector
#include "SmartData/IAttribute.h"
#undef vector
#include "Messages/Observable.h"
namespace ECBase { template<class T> class ECDynArray {}; }
namespace GUI { class Recipe; }
namespace SmartData {
class InternalStorage {};
class ObserverNotification : public Messages::Observable {
public:
 ObserverNotification() : Messages::Observable((observers = 0, *this)) {}
};
class IndexedPointerMemberLookup {};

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
// FUNCTION: 0x007275C0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other)
 : std::vector<unsigned int>(*(std::vector<unsigned int>*)((char*)other + 0xc)), ObserverNotification() {}




