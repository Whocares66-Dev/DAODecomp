// Candidate for 0x007F73E0 MapLocation::~MapLocation.

#include "MapLocationConnection.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)

// Preserve engine method names after the Windows SDK included by ECString.
#undef GetClassInfo
#undef RegisterClass
namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class IAttribute; class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
}

struct TlkString {
    int pad[10];
};



namespace SmartData {
#define ATTR(T) template<> class Attribute<T, NoMemberLookup, InternalStorage, ObserverNotification> { public: virtual void vf00(); T Get(); void* observableVftable; void* observers; T value; ~Attribute(); };
ATTR(float)
ATTR(TlkString)
ATTR(ECBase::ECString)
ATTR(bool)
#undef ATTR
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
    CCModule* GetModule();
    char pad0[0xcc];
    CGameObjectArray* objects;
};

extern CClientExoApp* g_clientExoApp;

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
};
}

class Base38 {
public:
    virtual void vf00();
};

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Base38 {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    int pad[0x34 / 4];
};
}

class MapLocation : public CGameObject, public SmartData::SmartObject {
public:
    int ownerMapId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> type;
    int terrain;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> state;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> lastState;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> x;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> y;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> name;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> tooltip;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> tag;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> areaTag;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> waypointOverride;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> recentlyActivated;
    unsigned char activatedOnce;
    char pad1[3];
    std::vector<MapLocationConnection> connections;
    virtual ~MapLocation();
    virtual void SaveToStruct(void* saveBlock);
};

// FUNCTION: 0x007F73E0
MapLocation::~MapLocation()
{
    int id = CGameObject_data.Get();
    g_clientExoApp->GetModule()->RemoveNamedSlot(((Stub*)&this->tag)->GetAddress_0xC(), id);
    CGameObjectArray* arr = g_clientExoApp->objects;
    arr->RemoveObject(CGameObject_data.Get());
}
