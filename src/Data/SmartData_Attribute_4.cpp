#include "ECBase/ECString.h"
#include <vector>
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)

namespace ECBase { class ECString; }
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N>
class Attribute {
public:
    ECBase::ECString* Get();
    ECBase::ECString GetText();
};
}

template<> void std::vector<void*>::_Tidy() throw();

class CCreatureAttribute;
namespace ECBase { template<class T> class ECDynArray; }

namespace SmartData {
inline IAttribute::~IAttribute() {}

class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N> class Attribute;
template<>
class Attribute<ECBase::ECDynArray<CCreatureAttribute*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public std::vector<void*>, public Messages::Observable {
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

// From src/Data/0x00403480_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x00403480
template<> ECBase::ECString SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetText()
{
    ECBase::ECString result;
    result = *Get();
    return result;
}

// From src/Data/0x006AED50_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x006AED50
SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
