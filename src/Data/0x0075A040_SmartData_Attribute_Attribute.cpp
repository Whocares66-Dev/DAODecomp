#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// Observable's verified header supplies its own vector layout.
#define std ObservableStd
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef std

namespace SmartData {
inline IAttribute::~IAttribute() {}

class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int id);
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
    virtual void* GetOwner();
    virtual void RefreshData();
};
}

class Ability;

// FUNCTION: 0x0075A040
template <>
SmartData::Attribute<Ability*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}


