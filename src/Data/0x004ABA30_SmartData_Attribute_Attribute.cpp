// Isolate the unused STL vector pulled in by IAttribute's hash_map header.
#define vector AttributeHashVector
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef vector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)

inline SmartData::IAttribute::~IAttribute() {}

namespace ECBase { template<class T> class ECDynArray {}; }
class PRCDownloadingContent;
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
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

// FUNCTION: 0x004ABA30
template<>
SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
