#include "WorldMapSwapMapsMessage.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
class wstring {
public:
    int proxy;
    union { wchar_t* ptr; int buf[4]; } storage;
    unsigned int size;
    unsigned int capacity;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

struct MapObject;
struct WorldMapClosedMessage {};
struct WorldMapPreTransitionMessage {};


unsigned int __cdecl Crc32Wide(void* data, int length);

struct MessageFactoryRegistry {
    static MessageFactoryRegistry* __cdecl Get();
    template<class T> void RegisterText(const std::wstring& name);
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    int pad;
};
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    int pad[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
};
}

namespace ECBase { template<class T> struct ECHashParams {}; template<class K, class V, class P> struct ECHashMap {}; }
namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct PointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

class IAttribute {
public:
    virtual void* FindMember(unsigned int key);
    virtual ~IAttribute();
    virtual int HasMember(unsigned int key);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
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
    IAttribute inner;
    static TokenManager* __cdecl Get();
    void SetObject(unsigned int key, void* obj);
};
}

class WorldMap : public SmartData::SmartObject {
public:
    WorldMap();
    static void* __cdecl StaticClassInfo();
    virtual void* GetClassInfo();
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
    return Crc32Wide(s.capacity >= 8 ? s.storage.ptr : (void*)&s.storage, s.size);
}

static __forceinline void Reg(SmartData::IAttribute* a, const wchar_t* nm, void* attr)
{
    std::wstring n(nm);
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
        std::wstring n(L"WorldMapClosedMessage");
        MessageFactoryRegistry::Get()->RegisterText<WorldMapClosedMessage>(n);
    }
    {
        std::wstring n(L"WorldMapPreTransitionMessage");
        MessageFactoryRegistry::Get()->RegisterText<WorldMapPreTransitionMessage>(n);
    }
    {
        std::wstring n(L"WorldMapSwapMapsMessage");
        MessageFactoryRegistry::Get()->RegisterText<WorldMapSwapMapsMessage>(n);
    }
    Reg(this, L"PrimaryMap", &primaryMap);
    Reg(this, L"SecondaryMap", &secondaryMap);
    Reg(this, L"FadeMap", &fadeMap);
    Reg(this, L"GUIStatus", &guiStatus);
    Reg(this, L"GUITravelStatus", &guiTravelStatus);
    Reg(this, L"LastClickedPinIndex", &lastClickedPinIndex);
    {
        std::wstring n(L"WorldMap");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int h = HashOf(n);
        tm->SetObject(h, this);
        tm->inner.SetMemberName(&n, h);
    }
}
