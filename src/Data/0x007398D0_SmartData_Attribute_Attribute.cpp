#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
// IAttribute's declarations do not require its legacy hash_map dependency.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef _HASH_MAP_

namespace GUI { class AppearanceSliderGroup; }
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
class ObserverNotification : public Messages::Observable {
public:
    static __forceinline const Messages::Observable& Initialize(Messages::Observable* value) {
        value->observers = 0;
        return *value;
    }
    ObserverNotification() : Messages::Observable(Initialize(this)) {}
};
class IndexedPointerMemberLookup {};
class InternalStorage {};
class Storage {
public:
    Storage(const std::vector<unsigned int>& other) : vec(other) {}
    std::vector<unsigned int> vec;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage, public ObserverNotification {
public:
    Attribute(const Attribute& other);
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
// FUNCTION: 0x007398D0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : Storage(other.vec) {}



