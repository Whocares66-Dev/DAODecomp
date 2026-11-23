#include <vector>
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)

namespace AbilityInstance_ns {}
class AbilityInstance;

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class PointerMemberLookup {};
class IndexedMemberLookup {};

inline IAttribute::~IAttribute() {}
template <class T, class L, class S, class N> class Attribute;
}

// Preserve the cleanup call through its potentially throwing member type.
namespace std {
template<> void vector<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::_Tidy() throw();
template <> inline vector<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::~vector() {
    void (vector::*tidy)() = &vector::_Tidy;
    (this->*tidy)();
}
}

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

// FUNCTION: 0x006F0BD0
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}


