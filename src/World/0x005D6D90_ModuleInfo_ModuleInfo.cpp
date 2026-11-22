// Candidate for 0x005D6D90 ModuleInfo::ModuleInfo. Check: python tools/daocheck.py <this file>

// The constructor and destructor of the field-name strings are out of line here.
#pragma optimize("", off)
#define __forceinline __declspec(noinline)
#include <windows.h>
#include <xstring>
#define throw(...)
#include "ECBase/ECString.h"
#undef throw
#undef __forceinline
#pragma optimize("", on)
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
// MessageObserver.h embeds a receiver declaration with different virtual return types.
namespace StandaloneReceiver {
#include "Messages/MessageReceiver.h"
}
typedef char ReceiverLayoutCheck[sizeof(StandaloneReceiver::Messages::MessageReceiver) == sizeof(Messages::MessageReceiver) ? 1 : -1];
// The map uses the out-of-line IAttribute defaults for these two slots.
#define HasMember(id) HasMember(id); static const int hasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int memberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

namespace ECBase {
template<class K> struct ECHashParams { int pad; };
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
class ObserverNotification { public: virtual ~ObserverNotification(); };

template<class T, class L, class S, class N>
class Attribute {
public:
    int pad[10];
    Attribute(void* value);
    ~Attribute();
};

template<>
class Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    int pad[13];
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class ModuleInfo : public SmartData::SmartObject {
public:
    ModuleInfo(void* name, void* displayName, void* description);
    virtual ~ModuleInfo();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr80;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrA8;
};



// FUNCTION: 0x005D6D90
ModuleInfo::ModuleInfo(void* name, void* displayName, void* description)
    : attr58(name), attr80(displayName), attrA8(description)
{
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* map = this;

    {
        std::wstring s(L"Name");
        unsigned int key = Crc32Wide(s._Myres >= 8 ? s.heap : (void*)s.buffer, s._Mysize);
        map->AddMember(key, &attr58);
        map->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"DisplayName");
        unsigned int key = Crc32Wide(s._Myres >= 8 ? s.heap : (void*)s.buffer, s._Mysize);
        map->AddMember(key, &attr80);
        map->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Description");
        unsigned int key = Crc32Wide(s._Myres >= 8 ? s.heap : (void*)s.buffer, s._Mysize);
        map->AddMember(key, &attrA8);
        map->SetMemberName(&s, key);
    }
}

