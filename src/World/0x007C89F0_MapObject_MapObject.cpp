#include "MapObject.h"

static __forceinline void RegisterLocationMember(MapObject *map,
                                                 const ECBase::ECString &name,
                                                 void *member, void *&key) {
  key = reinterpret_cast<void *>(Crc32Wide(name.c_str(), name.size()));
  map->AddMember(reinterpret_cast<unsigned int>(key), member);
  map->SetMemberName(const_cast<ECBase::ECString *>(&name),
                     reinterpret_cast<unsigned int>(key));
}

// FUNCTION: 0x007C89F0
MapObject::MapObject(void *arg)
    : CGameObject(0x13, 0xffffffff), type(0), resourceName(ECBase::ECString()),
      tag(ECBase::ECString()), locations(ECBase::ECDynArray<MapLocation *>(0)),
      trails(0),
      travelPathBeforeRandomEncounter(ECBase::ECDynArray<MapTravelPoint *>(0)),
      travelPathAfterRandomEncounter(ECBase::ECDynArray<MapTravelPoint *>(0)),
      ownResourceName(*(const ECBase::ECString *)arg),
      playerLocation(*(MapLocation **)&(arg = 0)) {
  RegisterLocationMember(this, L"Locations", &locations, arg);
  AddNamedMember(L"TravelPathBeforeRandomEncounter",
                 &travelPathBeforeRandomEncounter);
  AddNamedMember(L"TravelPathAfterRandomEncounter",
                 &travelPathAfterRandomEncounter);
  AddNamedMember(L"Tag", &tag);
  AddNamedMember(L"PlayerLocation", &playerLocation);
  AddNamedMember(L"Type", &type);
  AddNamedMember(L"ResourceName", &resourceName);
}
