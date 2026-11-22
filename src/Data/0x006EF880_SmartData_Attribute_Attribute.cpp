#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
// IAttribute does not use hash_map; avoid its unused STL dependency colliding
// with the vector declaration supplied by the verified Observable header.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef _HASH_MAP_

class CodexEntry;
namespace ECBase { template<class T> class ECDynArray; }
namespace SmartData {
inline IAttribute::~IAttribute() {}
class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public std::vector<void*>, public Messages::Observable {
public:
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

// FUNCTION: 0x006EF880
template<>
SmartData::Attribute<ECBase::ECDynArray<CodexEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
