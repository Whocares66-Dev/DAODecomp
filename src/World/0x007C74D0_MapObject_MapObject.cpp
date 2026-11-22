// Candidate for 0x007C74D0 MapObject::~MapObject.

#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)
namespace ECBase {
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

class Base38 {
public:
    virtual void f38();
    char pad0[52];
};

namespace SmartData {
struct IAttribute { virtual void FindMember(); };
struct NamedMemberLookup {};
struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};
struct PointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Base38 {
public:
    virtual void FindMember();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
};
}

class MapLocation;
class MapTravelPoint;
class MapTrail {
public:
    ~MapTrail();
    char data[0x4C];
};

namespace std {
template<> __declspec(noinline) void vector<MapTrail>::_Tidy();
template<> __forceinline vector<MapTrail>::~vector() { _Tidy(); }
}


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

class MapObject : public CGameObject, public SmartData::SmartObject {
public:
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> type;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> resourceName;
    char pad80[0x18];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> tag;
    char padA8[0x18];
    SmartData::Attribute<ECBase::ECDynArray<MapLocation*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> locations;
    char padD0[0xC];
    std::vector<MapTrail> trails;
    SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> travelPathBeforeRandomEncounter;
    char padFC[0xC];
    SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> travelPathAfterRandomEncounter;
    char pad118[0xC];
    std::wstring parentMapName;
    std::wstring ownResourceName;
    SmartData::Attribute<MapLocation*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> playerLocation;
    virtual void SaveToStruct(void* saveBlock);
    virtual ~MapObject();
};

#pragma inline_depth(0)
// FUNCTION: 0x007C74D0
MapObject::~MapObject()
{
    int iVar1 = this->CGameObject_data.Get();
    g_clientExoApp->GetModule()->RemoveNamedSlot(((Stub*)&this->tag)->GetAddress_0xC(), iVar1);
    CGameObjectArray* arr = g_clientExoApp->gameObjects;
    arr->RemoveObject(this->CGameObject_data.Get());
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&this->locations)->GetAddress_0xC())->DeleteAllVirtual(0);
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&this->travelPathBeforeRandomEncounter)->GetAddress_0xC())->DestroyAll(0);
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&this->travelPathAfterRandomEncounter)->GetAddress_0xC())->DestroyAll(0);
}

