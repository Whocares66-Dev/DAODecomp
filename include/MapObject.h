#pragma once
// MapObject: the world map object (WorldMap::LoadMapResources news 0x17C bytes;
// constructor 0x007C89F0). sizeof 0x17C (structs.csv / matched files), 0
// virtual slots own, 3 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "CGameObject.h"
#include "MapTrail.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerMemberLookup.h"
#include <stddef.h>
#include "MapLocation.h"
#include "MapTravelPoint.h"
class MapLocation;
class Resources;
class MapTravelPoint;
namespace Gff4
{
class RootedFile;
class BlockRef;
} // namespace Gff4

class MapObject : public CGameObject, public SmartData::SmartObject
{
  public:
    virtual ~MapObject();            // override slot 0, 0x007C81F0
    virtual MapObject *AsMapObject() // override slot 18: Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    virtual void SaveToStruct(Gff4::BlockRef *saveBlock); // override slot 21, 0x007C61B0
    // virtual ~MapObject();  // override slot 4 of the table at +24, 0x007C76A0
    // (not declared: secondary table) virtual ~MapObject();  // override slot 2
    // of the table at +32, 0x007C7680 (not declared: secondary table) virtual
    // ~MapObject();  // override slot 1 of the table at +52, 0x007C7690 (not
    // declared: secondary table) virtual ~MapObject();  // override slot 0 of the
    // table at +56, 0x007C76B0 (not declared: secondary table)
    void LoadFromSave(Gff4::BlockRef *save);                // 0x007C7DD0
    void LoadFromResource(Resources *resource);             // 0x007C8E40
    void CopyPinsFrom(MapObject *other);                    // 0x007C9440
    MapLocation *FindPinByString(ECBase::ECString *areaTag);            // 0x007C5E30
    MapLocation *FindPinByTag(const ECBase::ECString &tag); // 0x007C6110
    bool FindPinIndexByTag(const ECBase::ECString &tag,
                           unsigned *outIndex);                    // 0x007C5F40
    bool GetTrail(unsigned int index, MapTrail *outTrail);             // 0x007C76C0
    MapObject(ECBase::ECString *arg);                                          // 0x007C89F0
    MapLocation *PinAt(unsigned int index);                        // 0x007C5EE0
    void RegisterObjects();                                        // 0x007C63C0
    void ResolveRouteConnections();                                // 0x007C5FF0
    static int SaveTemplate(Gff4::RootedFile *rf);                 // 0x007C7CB0
    bool SetPlayerLocationByArea(const ECBase::ECString &areaTag); // 0x007C5D60
    unsigned char SetPlayerLocationByPinId(int pinId);             // 0x007C68E0
    void BuildTravelPath(unsigned int destIndex, bool buildPath,
                         MapLocation *startPin); // 0x007C7720

    SmartData::Attribute<int> type;                      // +0x70
    SmartData::Attribute<ECBase::ECString> resourceName; // +0x80
    SmartData::Attribute<ECBase::ECString> tag;          // +0xA8
    SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,
                         SmartData::IndexedPointerMemberLookup> locations; // +0xD0
    ECBase::ECDynArray<MapTrail> trails;                                   // +0xEC
    SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,
                         SmartData::IndexedPointerMemberLookup>
        travelPathBeforeRandomEncounter; // +0xFC
    SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,
                         SmartData::IndexedPointerMemberLookup>
        travelPathAfterRandomEncounter;                                                 // +0x118
    ECBase::ECString parentMapName;                                                     // +0x134
    ECBase::ECString ownResourceName;                                                   // +0x150
    SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup> playerLocation; // +0x16C
};
typedef char MapObject_off_type[offsetof(MapObject, type) == 0x70 ? 1 : -1];
typedef char MapObject_off_resourceName[offsetof(MapObject, resourceName) == 0x80 ? 1 : -1];
typedef char MapObject_off_tag[offsetof(MapObject, tag) == 0xA8 ? 1 : -1];
typedef char MapObject_off_locations[offsetof(MapObject, locations) == 0xD0 ? 1 : -1];
typedef char MapObject_off_trails[offsetof(MapObject, trails) == 0xEC ? 1 : -1];
typedef char MapObject_off_travelPathBeforeRandomEncounter[offsetof(MapObject, travelPathBeforeRandomEncounter) == 0xFC
                                                               ? 1
                                                               : -1];
typedef char
    MapObject_off_travelPathAfterRandomEncounter[offsetof(MapObject, travelPathAfterRandomEncounter) == 0x118 ? 1 : -1];
typedef char MapObject_off_parentMapName[offsetof(MapObject, parentMapName) == 0x134 ? 1 : -1];
typedef char MapObject_off_ownResourceName[offsetof(MapObject, ownResourceName) == 0x150 ? 1 : -1];
typedef char MapObject_off_playerLocation[offsetof(MapObject, playerLocation) == 0x16C ? 1 : -1];
typedef char MapObject_size[sizeof(MapObject) == 0x17C ? 1 : -1];
