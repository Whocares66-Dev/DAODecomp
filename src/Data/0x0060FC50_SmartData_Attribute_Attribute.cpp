#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
// IAttribute uses no hash_map declarations; avoid its legacy STL dependency
// conflicting with the vector declaration in Observable.h.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef _HASH_MAP_

namespace ECBase { template<class T> class ECDynArray; }
namespace GUI { class HighlightInfo; }
namespace SmartData {
inline IAttribute::~IAttribute() {}

class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public std::vector<void*>, public Messages::Observable {
public:
    virtual ~Attribute();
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

// FUNCTION: 0x0060FC50
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
