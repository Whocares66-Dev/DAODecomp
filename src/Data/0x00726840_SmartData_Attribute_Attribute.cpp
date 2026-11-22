#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// Keep Observable's legacy vector separate from the standard library vector.
#define std ObservableStd
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef std

inline SmartData::IAttribute::~IAttribute() {}

namespace GUI { class Recipe; }
namespace ECBase { template<class T> class ECDynArray; }
namespace SmartData {
class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class Lookup, class Storage, class Notification>
class Attribute : public IAttribute, public ObservableStd::vector<void*>, public Messages::Observable {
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

// FUNCTION: 0x00726840
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
