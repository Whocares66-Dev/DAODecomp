#pragma once
// MapLocation: a pin on a MapObject's map, 0x1CC bytes
// (MapObject::LoadFromResource 0x007C923F pushes 0x1CC before operator new,
// then the constructor 0x007F7AE0).
#include <stddef.h>
#include "ECBase/ECDynArray.h"
#include "CGameObject.h"
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "TlkString.h"
#include "ECBase/ECString.h"
#include "MapLocationConnection.h"
class LocString;
namespace Gff4 { class StructReader; }

class MapLocation : public CGameObject, public SmartData::SmartObject
{
  public:
    MapLocation(unsigned int owner);     // 0x007F7AE0
    virtual ~MapLocation();              // 0x007F73E0
    virtual MapLocation *AsMapLocation() // override slot 19: Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    virtual void SaveToStruct(Gff4::BlockRef *saveBlock); // slot 21, 0x007F6B60

    void SetLocName(LocString *update);                     // 0x00652600
    void SetStatus(int status, bool flag);             // 0x0066DA00
    unsigned int GetConnectionCount();                 // 0x007C5A70
    void RegisterObject(int ownerMapId);               // 0x007F6A80
    bool GetConnection(unsigned int index, MapLocationConnection *out); // 0x007F6C60
    void LoadFromResource(Gff4::StructReader *resourceStruct);       // 0x007F6CE0
    void LoadFromSave(Gff4::BlockRef *saveStruct);               // 0x007F7090
    void AddConnection(int a, int b, int c);           // 0x007F82C0

    unsigned int ownerMapId;                                 // +0x70
    SmartData::Attribute<int> type;                          // +0x74
    int terrain;                                             // +0x84
    SmartData::Attribute<int> state;                         // +0x88
    SmartData::Attribute<int> lastState;                     // +0x98
    SmartData::Attribute<float> x;                           // +0xA8
    SmartData::Attribute<float> y;                           // +0xB8
    SmartData::Attribute<TlkString> name;                    // +0xC8
    SmartData::Attribute<TlkString> tooltip;                 // +0xFC
    SmartData::Attribute<ECBase::ECString> tag;              // +0x130
    SmartData::Attribute<ECBase::ECString> areaTag;          // +0x158
    SmartData::Attribute<ECBase::ECString> waypointOverride; // +0x180
    SmartData::Attribute<bool> recentlyActivated;            // +0x1A8
    unsigned char activatedOnce;                             // +0x1B8
    unsigned char pad1B9[3];
    ECBase::ECDynArray<MapLocationConnection> connections; // +0x1BC
};

typedef char MapLocation_off_ownerMapId[offsetof(MapLocation, ownerMapId) == 0x70 ? 1 : -1];
typedef char MapLocation_off_areaTag[offsetof(MapLocation, areaTag) == 0x158 ? 1 : -1];
typedef char MapLocation_off_connections[offsetof(MapLocation, connections) == 0x1BC ? 1 : -1];
typedef char MapLocation_size[sizeof(MapLocation) == 0x1CC ? 1 : -1];

// Free functions defined in MapLocation.cpp, declared here once for all users.
namespace Gff4
{
class RootedFile;
} // namespace Gff4

namespace Gff4
{
unsigned int DefineMapLocationStruct(RootedFile *);
} // namespace Gff4
