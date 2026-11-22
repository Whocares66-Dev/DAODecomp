#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
// IAttribute does not use its legacy hash_map dependency here.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef _HASH_MAP_

namespace SmartData {
class IndexedMemberLookup {}; class InternalStorage {}; class NoMemberLookup {};
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification() : Messages::Observable(Initialize(this)) {}
private:
    static __forceinline const Messages::Observable& Initialize(Messages::Observable* value) {
        value->observers = 0;
        return *value;
    }
};
template<class T,class L,class S,class N> class Attribute;
}
namespace ECBase { template<class T> class ECDynArray {}; }

namespace SmartData {
template<class T,class L,class S,class N>
class Attribute : public IAttribute, public std::vector<Attribute<float,NoMemberLookup,InternalStorage,ObserverNotification> >, public ObserverNotification {
public:
 Attribute(void*);
 virtual void* FindMember(unsigned int token); virtual ~Attribute();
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
// FUNCTION: 0x007B7720
template<> SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute(void* other)
: std::vector<Attribute<float,NoMemberLookup,InternalStorage,ObserverNotification> >(*(std::vector<Attribute<float,NoMemberLookup,InternalStorage,ObserverNotification> >*)((char*)other + 12)) {}

