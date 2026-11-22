// Keep the VC8 hash containers' vector separate from the Observable ABI declaration.
#define vector VC8Vector
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef vector
// Supply the original default initialization omitted by the shared declaration.
#define observers observers; Observable() : observers(0) {}
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef observers
class HeroInfo;
namespace ECBase { template<class T> class ECDynArray {}; }
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification : public Messages::Observable {
public:
    ObserverNotification() {}
};
class Storage {
public:
    Storage(void* p) : value(*(std::vector<unsigned int>*)p) {}
    std::vector<unsigned int> value;
};
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Storage, public ObserverNotification {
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
// FUNCTION: 0x006D0430
template<> SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other)
    : Storage((char*)other + 0xc)
{
}




