#include "Messages/Observable.h"
// IAttribute does not use its legacy hash_map dependency.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"
#undef _HASH_MAP_

namespace ECBase { template<class T> class ECDynArray {}; }
namespace GUI { namespace GUICommunityFeatures { struct tagFilterData; } }
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification : public Messages::Observable {
public:
    static __forceinline Messages::Observable& Initialize(Messages::Observable* p) { p->observers = 0; return *p; }
    ObserverNotification() : Messages::Observable(Initialize(this)) {}
};

class Storage {
public:
    typedef std::vector<unsigned int> Value;
    Storage(void* v) : vec(*static_cast<Value*>(v)) {}
    Value vec;
};

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage, public ObserverNotification {
public:
    Attribute(void* value);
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

// FUNCTION: 0x00624D80
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value) : Storage(value)
{
}
