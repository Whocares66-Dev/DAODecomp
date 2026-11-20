// Candidate for 0x007C74D0 MapObject::~MapObject.

namespace std {
template <class T>
class vector {
public:
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
class wstring {
public:
    ~wstring();
    int pad[7];
};
}

namespace ECBase {
class ECString {
public:
    int pad[10];
};
struct unk_ptr;
template<class T> struct ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
template <class T>
class ECDynArray {
public:
    void DeleteAllVirtual(unsigned char freeStorage);
    void DestroyAll(char freeStorage);
};
}

namespace SmartData {
struct IAttribute;
struct NamedMemberLookup {};
struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};
struct PointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int Get();
    void* GetAddress_0xC();
};

template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
};

class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    char pad0[4];
};
}

class MapLocation;
class MapTravelPoint;
class MapTrail;

class Stub {
public:
    void* GetAddress_0xC();
};

class CCModule {
public:
    void RemoveNamedSlot(void* name, int id);
};

class CGameObjectArray {
public:
    bool RemoveObject(unsigned int id);
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* gameObjects;
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

class CGameObject {
public:
    virtual ~CGameObject();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x4;
    char pad0[0x18 - 5];
};

namespace Messages {
class MessageObserver {
public:
    virtual void OnNotify(void* message);
    char pad0[16];
};
}

class Base38 {
public:
    virtual void f38();
    char pad0[52];
};

class MapObject : public CGameObject, public SmartData::SmartObject, public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public Base38 {
public:
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> type;
    char pad70[0xF];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> resourceName;
    char pad80[0x27];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> tag;
    char padA8[0x27];
    SmartData::Attribute<ECBase::ECDynArray<MapLocation*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> locations;
    char padD0[0x1B];
    std::vector<MapTrail> trails;
    SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> travelPathBeforeRandomEncounter;
    char padFC[0x1B];
    SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> travelPathAfterRandomEncounter;
    char pad118[0x1B];
    std::wstring parentMapName;
    std::wstring ownResourceName;
    SmartData::Attribute<MapLocation*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> playerLocation;
    char pad16C[0xF];
    virtual ~MapObject();
};

// FUNCTION: 0x007C74D0
MapObject::~MapObject()
{
    int iVar1 = this->field_0x4.Get();
    g_clientExoApp->GetModule()->RemoveNamedSlot(((Stub*)&this->tag)->GetAddress_0xC(), iVar1);
    CGameObjectArray* arr = g_clientExoApp->gameObjects;
    arr->RemoveObject(this->field_0x4.Get());
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&this->locations)->GetAddress_0xC())->DeleteAllVirtual(0);
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&this->travelPathBeforeRandomEncounter)->GetAddress_0xC())->DestroyAll(0);
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&this->travelPathAfterRandomEncounter)->GetAddress_0xC())->DestroyAll(0);
}

