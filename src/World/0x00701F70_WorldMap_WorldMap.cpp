#include "WorldMapSwapMapsMessage.h"  // verified class header (tools/adopt.py)
// Recovered message headers embed independent versions of their base types.
#define ClassInfo PreTransitionClassInfo
#define Message PreTransitionMessageBase
#define GameMessage PreTransitionGameMessage
#include "WorldMapPreTransitionMessage.h"
#undef GameMessage
#undef Message
#undef ClassInfo
#define ClassInfo ClosedClassInfo
#define Message ClosedMessageBase
#define GameMessage ClosedGameMessage
#include "WorldMapClosedMessage.h"
#undef GameMessage
#undef Message
#undef ClassInfo
#include "SmartData/IAttribute.h"
#define ClassInfo ObserverClassInfo
#include "Messages/MessageObserver.h"
#undef ClassInfo
#define Messages ReceiverDeclarations
#include "Messages/MessageReceiver.h"
#undef Messages
#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Messages

struct MapObject;
namespace std {
template<> vector<MapObject*>::vector(size_type);
template<> vector<MapObject*>::~vector();
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

// Word storage preserves the original local-string stack and GS layout.
// Operations still use the standard string declaration.
class LocalWideString {
    int storage[sizeof(std::wstring) / sizeof(int)];
public:
    __forceinline LocalWideString(const wchar_t* text) {
        ((std::wstring*)storage)->std::basic_string<wchar_t>::basic_string(text);
    }
    __forceinline ~LocalWideString() {
        ((std::wstring*)storage)->std::basic_string<wchar_t>::~basic_string();
    }
    __forceinline operator const std::wstring&() const { return *(const std::wstring*)storage; }
    __forceinline std::wstring* operator&() { return (std::wstring*)storage; }
};

unsigned int __cdecl Crc32Wide(void* data, int length);

struct MessageFactoryRegistry {
    static MessageFactoryRegistry* __cdecl Get();
    template<class T> void RegisterText(const std::wstring& name);
};

namespace ECBase { template<class T> struct ECHashParams {}; template<class K, class V, class P> struct ECHashMap {}; }
namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct PointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

class AttributeSecond {
public:
    virtual void GetValue();
    int pad[2];
};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public AttributeSecond {
public:
    virtual void* FindMember(unsigned int key);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual int IAttribute::HasMember(unsigned int key);
    virtual unsigned int IAttribute::GetMemberId(void* name);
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
    Attribute(const T& v) throw();
    ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual ~SmartObject();
    void* RegisterClass();
    char pad0[0x58 - 0x2c];
};

class TokenManager {
public:
    int pad;
    Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> inner;
    static TokenManager* __cdecl Get();
    void SetObject(unsigned int key, void* obj);
};
}

class WorldMap : public SmartData::SmartObject {
public:
    WorldMap();
    static void* __cdecl StaticClassInfo();
    virtual Messages::ObserverClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~WorldMap();
    std::vector<MapObject*> maps;
    SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> primaryMap;
    SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> secondaryMap;
    SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fadeMap;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> guiStatus;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> guiTravelStatus;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> lastClickedPinIndex;
    std::wstring encounterArea;
    std::wstring encounterWaypoint;
    unsigned char transitionBegun;
};

static inline unsigned int HashOf(const std::wstring& s)
{
    return Crc32Wide((void*)s.c_str(), s.size());
}

static __forceinline void Reg(SmartData::IAttribute* a, const wchar_t* nm, void* attr)
{
    LocalWideString n(nm);
    unsigned int h = HashOf(n);
    a->AddMember(h, attr);
    a->SetMemberName(&n, h);
}
// FUNCTION: 0x00701F70
WorldMap::WorldMap()
    : maps(0),
      primaryMap(0),
      secondaryMap(0),
      fadeMap(0),
      guiStatus(0),
      guiTravelStatus(0),
      lastClickedPinIndex(0)
{
    transitionBegun = 0;
    if (*(int*)StaticClassInfo() == -1) {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
    }
    {
        LocalWideString n(L"WorldMapClosedMessage");
        MessageFactoryRegistry::Get()->RegisterText<WorldMapClosedMessage>(n);
    }
    {
        LocalWideString n(L"WorldMapPreTransitionMessage");
        MessageFactoryRegistry::Get()->RegisterText<WorldMapPreTransitionMessage>(n);
    }
    {
        LocalWideString n(L"WorldMapSwapMapsMessage");
        MessageFactoryRegistry::Get()->RegisterText<WorldMapSwapMapsMessage>(n);
    }
    Reg(this, L"PrimaryMap", &primaryMap);
    Reg(this, L"SecondaryMap", &secondaryMap);
    Reg(this, L"FadeMap", &fadeMap);
    Reg(this, L"GUIStatus", &guiStatus);
    Reg(this, L"GUITravelStatus", &guiTravelStatus);
    Reg(this, L"LastClickedPinIndex", &lastClickedPinIndex);
    {
        LocalWideString n(L"WorldMap");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int h = HashOf(n);
        tm->SetObject(h, this);
        ((SmartData::IAttribute*)&tm->inner)->SetMemberName(&n, h);
    }
}
