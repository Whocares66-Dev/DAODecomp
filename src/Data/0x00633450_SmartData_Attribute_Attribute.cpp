#include <vector>
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)

inline SmartData::IAttribute::~IAttribute() {}

namespace AbilityInstance_ns {}
class AbilityInstance;

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class PointerMemberLookup {};
class IndexedMemberLookup {};

template <class T, class L, class S, class N> class Attribute;
}

// This element cleanup can propagate exceptions, as in the original instantiation.
template<> void std::vector<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::_Tidy() throw();
template <> std::vector<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::~vector();

namespace SmartData {
template <class T, class L, class S, class N>
class Attribute : public IAttribute, public std::vector<Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification> >, public Messages::Observable {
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
    virtual void* GetOwner();
    virtual void RefreshData();
};
}

namespace ECBase {
template <class T>
class ECDynArray {};
}

// FUNCTION: 0x00633450
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}


