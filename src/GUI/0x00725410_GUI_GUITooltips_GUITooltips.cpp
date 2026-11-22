// Candidate for 0x006CBC20 GUI::GUITooltips::~GUITooltips

namespace ECBase {
class ECString { public: int pad[10]; };
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
class TlkString { public: int u; };
namespace std { class wstring { public: wstring(); wstring(const wchar_t*); ~wstring(); int pad0; union { wchar_t* ptr; wchar_t buf[8]; }; unsigned size, cap; }; }
unsigned int Crc32Wide(void*, int);

namespace SmartData {
class NoMemberLookup { public: int unused; };
class NamedMemberLookup { public: int unused; };
class InternalStorage { public: int unused; };
class ObserverNotification { public: int unused; };

template<class T, class L, class S, class N>
class Attribute {
public:
    __declspec(noalias) Attribute(const T&) throw();
    ~Attribute();
    int pad[4];
};

template<class L, class S, class N>
class Attribute<TlkString, L, S, N> {
public:
    ~Attribute();
    int pad[13];
};

template<class L, class S, class N>
class Attribute<ECBase::ECString, L, S, N> {
public:
    Attribute(const std::wstring&);
    ~Attribute();
    int pad[10];
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class IAttribute {
public:
 virtual void* FindMember(unsigned);
 virtual ~IAttribute();
 virtual int HasMember(unsigned);
 virtual void AddMember(unsigned, void*);
 virtual void RemoveMember(unsigned);
 virtual unsigned char SetMemberName(void*, unsigned);
};
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
}
namespace Messages {
class Observable {
public:
    virtual void GetOwner3();
    virtual void AddObserver(void* o);
    virtual void RemoveObserver(void* o);
    virtual void NotifyObservers();
};
}
namespace SmartData {
class SmartObject;
class TokenManager {
public: int unk0; Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> unk4;
public: static TokenManager* Get(); void SetObject(unsigned int, SmartObject*);
};
typedef Messages::Observable AttrBaseB;
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBaseB {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    char pad[0xc0 - 0x24];
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const std::wstring&, const std::wstring&, int, unsigned, unsigned);
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
};
class GUITooltips : public GUIScene {
public:
    GUITooltips();
    virtual ~GUITooltips();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unkC0, unkE8, unk110;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk138, unk148, unk158;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk168, unk178, unk188, unk198, unk1A8, unk1B8;
};
}
__forceinline unsigned NameHash(const std::wstring& name) {
 wchar_t* data = name.ptr; if (name.cap < 8) data = (wchar_t*)name.buf;
 return Crc32Wide(data, name.size);
}
__forceinline void RegisterObject(SmartData::SmartObject* object, const std::wstring& name) {
 SmartData::TokenManager* manager = SmartData::TokenManager::Get();
 unsigned hash = NameHash(name);
 manager->SetObject(hash, object);
 manager->unk4.SetMemberName((void*)&name, hash);
}
__forceinline void RegisterMember(SmartData::IAttribute* attributes, void* member, const std::wstring& name) {
 unsigned hash = NameHash(name);
 attributes->AddMember(hash, member);
 attributes->SetMemberName((void*)&name, hash);
}
// FUNCTION: 0x00725410
GUI::GUITooltips::GUITooltips() : GUIScene(L"Tooltips", L"Tooltips", 8, 0, 0),
 unkC0(std::wstring()), unkE8(std::wstring()), unk110(std::wstring()),
 unk138(0), unk148(0), unk158(0), unk168(0.0f), unk178(0.0f), unk188(0.0f), unk198(0.0f), unk1A8(0.0f), unk1B8(0.0f) {
 RegisterObject(this, L"GUITooltips");
 RegisterMember(this, &unkC0, L"TooltipText");
 RegisterMember(this, &unkE8, L"TooltipCompare0");
 RegisterMember(this, &unk110, L"TooltipCompare1");
 RegisterMember(this, &unk138, L"TooltipType");
 RegisterMember(this, &unk148, L"HostAnchor");
 RegisterMember(this, &unk158, L"TooltipAnchor");
 RegisterMember(this, &unk168, L"MinTooltipWidth");
 RegisterMember(this, &unk178, L"MaxTooltipWidth");
 RegisterMember(this, &unk188, L"HostX");
 RegisterMember(this, &unk198, L"HostY");
 RegisterMember(this, &unk1A8, L"HostWidth");
 RegisterMember(this, &unk1B8, L"HostHeight");
}
