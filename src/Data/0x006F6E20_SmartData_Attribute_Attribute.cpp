#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
// The verified Observable header supplies the vector declaration; no hash map is used here.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
class ConversationRecord;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    __forceinline IndexedPointerMemberLookup(const void* other) {
        ((std::vector<unsigned int>*)((char*)this))->std::vector<unsigned int>::vector(*(const std::vector<unsigned int>*)((const char*)other + 12));
    }
};
class InternalStorage {};
class ObserverInitialization : public Messages::Observable {
public:
    __forceinline ObserverInitialization() { observers = 0; }
};
class ObserverNotification : public ObserverInitialization {};
template<class T, template<class> class L, class S, class N>
class Attribute : public IAttribute, public L<T>, public N {
public:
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

    int unk0C[4];
};
}
// FUNCTION: 0x006F6E20
template<> SmartData::Attribute<ECBase::ECDynArray<ConversationRecord*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationRecord*> >(&other), ObserverNotification() {}



