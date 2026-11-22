#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
// IAttribute does not use hash_map; avoid its incompatible STL vector declaration.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
class ArmyInfo;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
class ObserverNotification : public Messages::Observable {
public:
        static __forceinline Messages::Observable& InitializeObservers(Messages::Observable* observable) {
        observable->observers = 0;
        return *observable;
    }
    ObserverNotification() : Messages::Observable(InitializeObservers(this)) {}
};
class IndexedPointerMemberLookup {};
class InternalStorage { public: std::vector<unsigned int> value; InternalStorage(const std::vector<unsigned int>& other) : value(other) {} };
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public S, public N {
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
// FUNCTION: 0x006FD8E0
template<>
SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other) : InternalStorage(*(std::vector<unsigned int>*)((char*)other + 0xc)) {}



