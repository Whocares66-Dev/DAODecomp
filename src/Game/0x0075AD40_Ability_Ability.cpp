#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int allocator;
    union { wchar_t* ptr; int buf[4]; } storage;
    unsigned size;
    unsigned capacity;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase { struct ECString { int v; }; template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
struct TlkString { int v; };

namespace Messages {
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void*);
};
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct PointerMemberLookup {};

struct NamedMemberLookup {};

class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
namespace detail {}
class ObserverNotification { public: virtual ~ObserverNotification(); };
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    int unk8;
    T value;
    Attribute(const T& v) throw();
    virtual ~Attribute();
};
template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int data[10];
    Attribute(const std::wstring& v);
    ~Attribute();
};
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    int pad[13];
    virtual void FindMember();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> NamedAttribute;

class SmartObject : public Messages::MessageObserver, public NamedAttribute {
public:
    SmartObject();
    virtual ~SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
};
}

unsigned int Crc32Wide(void* data, int length);


class Ability : public SmartData::SmartObject {
public:
    Ability();
    virtual ~Ability();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m058;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m068;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m078;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m088;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m098;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m0A8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m0D0;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m0F8;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m108;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m118;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m128;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m138;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m148;
    SmartData::Attribute<Ability*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m158;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m168;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m178;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m188;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m198;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m1A8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m1B8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m1C8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m1D8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m1E8;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m1F8;
};

template<> __declspec(noinline)
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const int& v) throw() { value = v; unk8 = 0; }

// FUNCTION: 0x0075AD40
Ability::Ability()
    : m058(0u),
    m068(0u),
    m078(0u),
    m088(0u),
    m098(false),
    m0A8(std::wstring()),
    m0D0(std::wstring()),
    m0F8(0u),
    m108(0u),
    m118(0.0f),
    m128(0.0f),
    m138(0.0f),
    m148(0.0f),
    m158((Ability*)0),
    m168(-1),
    m178(0),
    m188(-1),
    m198(-1),
    m1A8(0),
    m1B8(-1),
    m1C8(-1),
    m1D8(-1),
    m1E8(-1),
    m1F8(0)
{
    unsigned int h;
    { std::wstring s(L"ID"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m058); ia->SetMemberName(&s, h); }
    { std::wstring s(L"AbilityType"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m068); ia->SetMemberName(&s, h); }
    { std::wstring s(L"UseType"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m078); ia->SetMemberName(&s, h); }
    { std::wstring s(L"ShowInChargen"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m088); ia->SetMemberName(&s, h); }
    { std::wstring s(L"RequiresCombatTraining"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m098); ia->SetMemberName(&s, h); }
    { std::wstring s(L"Name"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m0A8); ia->SetMemberName(&s, h); }
    { std::wstring s(L"Icon"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m0D0); ia->SetMemberName(&s, h); }
    { std::wstring s(L"Conditions"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m0F8); ia->SetMemberName(&s, h); }
    { std::wstring s(L"ConditionMode"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m108); ia->SetMemberName(&s, h); }
    { std::wstring s(L"Cooldown"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m118); ia->SetMemberName(&s, h); }
    { std::wstring s(L"Cost"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m128); ia->SetMemberName(&s, h); }
    { std::wstring s(L"CostUpkeep"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m138); ia->SetMemberName(&s, h); }
    { std::wstring s(L"CostPerHit"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m148); ia->SetMemberName(&s, h); }
    { std::wstring s(L"PrereqAbility"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m158); ia->SetMemberName(&s, h); }
    { std::wstring s(L"PrereqAbilityID"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m168); ia->SetMemberName(&s, h); }
    { std::wstring s(L"PrereqLevel"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m178); ia->SetMemberName(&s, h); }
    { std::wstring s(L"PrereqAttributeID"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m188); ia->SetMemberName(&s, h); }
    { std::wstring s(L"PrereqAttributeValue"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m198); ia->SetMemberName(&s, h); }
    { std::wstring s(L"Speed"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m1A8); ia->SetMemberName(&s, h); }
    { std::wstring s(L"GUIType"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m1B8); ia->SetMemberName(&s, h); }
    { std::wstring s(L"NameStrRef"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m1C8); ia->SetMemberName(&s, h); }
    if (false) { std::wstring unused(L"unused"); }
    { std::wstring s(L"DescStrRef"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m1D8); ia->SetMemberName(&s, h); }
    { std::wstring s(L"TooltipStrRef"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m1E8); ia->SetMemberName(&s, h); }
    { std::wstring s(L"Rank"); h = Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size); SmartData::NamedAttribute* ia = this; ia->AddMember(h, &m1F8); ia->SetMemberName(&s, h); }
}



