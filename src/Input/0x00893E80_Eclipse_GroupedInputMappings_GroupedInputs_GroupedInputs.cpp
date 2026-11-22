// MessageObserver supplies its own base declarations. Isolate the legacy versions.
namespace StandaloneBases {
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
}
#include <windows.h>
#include <vector>
#include <xstring>
// The executable calls the wide string literal constructor out of line.
#define __forceinline __declspec(noinline)
#define throw(spec)
#pragma optimize("", off)
#include "ECBase/ECString.h"
#pragma optimize("", on)
#undef throw
#undef __forceinline
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
#include <hash_map>
// These two base implementations are defined in Data/IAttribute.cpp and
// inherited by the named-member attribute in the GroupedInputs vtable.
#define HasMember(id) HasMember(id); static const int hasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

namespace std {
template<> void vector<void*>::_Tidy() throw();
template<> __forceinline vector<void*>::~vector() { _Tidy(); }
}

namespace ECBase {
template<class K, class V, class P> struct ECHashMap { int pad[1]; };
template<class K> struct ECHashParams { int pad[1]; };
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

class AttrNotify {
public:
    virtual void vf00();
};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};

template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public AttrNotify {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* CreateMemberIterator();
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    int pad[0xd];
    ~Attribute();
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace Eclipse {
namespace GroupedInputMappings {
class GroupedInputs : public SmartData::SmartObject {
public:
    virtual ~GroupedInputs();
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field58;
    char p58[0xf];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field68;
    char p68[0xf];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field78;
    char p78[0x27];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldA0;
    char pA0[0x27];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fieldC8;
    char pC8[0x27];
    std::vector<void*> firstKeyMappings;
    std::vector<void*> secondKeyMappings;
    char p110[0xc];
    std::wstring name;
    char p138[4];
};
}
}

#pragma inline_depth(0)
// FUNCTION: 0x00893E80
Eclipse::GroupedInputMappings::GroupedInputs::~GroupedInputs()
{
    SmartData::IAttribute* attr = this;
    {
        std::wstring desc(L"Description");
        attr->RemoveMember(attr->GetMemberId(&desc));
    }
    {
        std::wstring desc(L"PrimaryMappedKey");
        attr->RemoveMember(attr->GetMemberId(&desc));
    }
    {
        std::wstring desc(L"SecondaryMappedKey");
        attr->RemoveMember(attr->GetMemberId(&desc));
    }
    {
        std::wstring desc(L"RemappingPrimary");
        attr->RemoveMember(attr->GetMemberId(&desc));
    }
    {
        std::wstring desc(L"RemappingSecondary");
        attr->RemoveMember(attr->GetMemberId(&desc));
    }
}





