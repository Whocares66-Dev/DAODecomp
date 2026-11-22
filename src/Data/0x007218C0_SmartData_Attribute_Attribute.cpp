#include "Messages/Observable.h"
// The verified Observable header supplies its own vector; no hash containers
// are used in this translation unit.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"
namespace SmartData { class NoMemberLookup {}; class IndexedMemberLookup {}; class InternalStorage; class ObserverNotification; template<class T,class L,class S,class N> class Attribute; }
namespace ECBase { template<class T> class ECDynArray { public: ECDynArray(const ECDynArray&); ~ECDynArray(); int pad[3]; }; }
namespace SmartData {
class InternalStorage { public: ECBase::ECDynArray<Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> > value; __forceinline InternalStorage(const ECBase::ECDynArray<Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> >& other, Core::Vector*& observers) : value(other) { observers = 0; } };
class ObserverNotification : public InternalStorage, public Messages::Observable { public: __forceinline ObserverNotification(const ECBase::ECDynArray<Attribute<bool,NoMemberLookup,InternalStorage,ObserverNotification> >& other) : InternalStorage(other, observers) {} };
template<class T,class L,class S,class N> class Attribute : public IAttribute, public ObserverNotification { public:
    Attribute(const Attribute& other);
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
};
}
// FUNCTION: 0x007218C0
template<> SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute(const Attribute& other) : IAttribute(), ObserverNotification(other.value) {}
