// MessageObserver supplies its own base declarations. Isolate the legacy versions.
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include <windows.h>
#include <vector>
#include "ECBase/ECString.h"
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

// Integer storage preserves the original temporary's non-GS stack slot.
// The contained object still uses the real ECString constructor and destructor.
class MemberName {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
public:
    __forceinline ECBase::ECString& value() {
        return *reinterpret_cast<ECBase::ECString*>(storage);
    }
    __forceinline MemberName(const wchar_t* text) { value().ECString::ECString(text); }
    __forceinline ~MemberName() { value().~ECString(); }
};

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
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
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
    ECBase::ECString name;
    char p138[4];
};
}
}

// Inline vector destruction once, leaving its _Tidy call out of line.
#pragma inline_depth(1)
// FUNCTION: 0x00893E80
Eclipse::GroupedInputMappings::GroupedInputs::~GroupedInputs()
{
    SmartData::IAttribute* attr = this;
    {
        MemberName desc(L"Description");
        attr->RemoveMember(attr->GetMemberId(&desc.value()));
    }
    {
        MemberName desc(L"PrimaryMappedKey");
        attr->RemoveMember(attr->GetMemberId(&desc.value()));
    }
    {
        MemberName desc(L"SecondaryMappedKey");
        attr->RemoveMember(attr->GetMemberId(&desc.value()));
    }
    {
        MemberName desc(L"RemappingPrimary");
        attr->RemoveMember(attr->GetMemberId(&desc.value()));
    }
    {
        MemberName desc(L"RemappingSecondary");
        attr->RemoveMember(attr->GetMemberId(&desc.value()));
    }
}





