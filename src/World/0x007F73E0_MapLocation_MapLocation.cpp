#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Candidate for 0x007F73E0 MapLocation::~MapLocation.

#include "MapLocationConnection.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)

// Preserve engine method names after the Windows SDK included by ECString.
#undef GetClassInfo
#undef RegisterClass



struct TlkString {
    int pad[10];
};





#include "Stub.h"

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



class Base38 {
public:
    virtual void vf00();
};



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
