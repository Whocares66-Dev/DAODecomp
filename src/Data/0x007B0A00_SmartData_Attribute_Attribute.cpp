#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace ECBase { template<class T> class ECDynArray {}; }
class PartyTacticEntry;
namespace SmartData {

class IndexedPointerMemberLookup {};
class InternalStorage {
public:
    __forceinline InternalStorage(const void* other) {
        ((std::vector<unsigned int>*)((char*)this + 4))->std::vector<unsigned int>::vector(*(const std::vector<unsigned int>*)((const char*)other + 12));
        *(int*)((char*)this) = 0;
    }
};
class ObserverNotification : public InternalStorage {
public:
    virtual ~ObserverNotification();
    int unk04;
    __forceinline ObserverNotification(const void* other) : InternalStorage(other) {}
};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public N {
public:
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
    int value[4];
    Attribute(const Attribute& other);
};
}
// FUNCTION: 0x007B0A00
template<> SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : SmartData::ObserverNotification(&other) {}


