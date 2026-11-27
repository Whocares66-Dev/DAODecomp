#include "MapLocation.h"
#include "MapLocationConnection.h"
#include <vector>

template<> ECBase::ECDynArray<MapLocationConnection>::ECDynArray(unsigned int);

template<> ECBase::ECDynArray<MapLocationConnection>::~ECDynArray();

inline MapLocationConnection::~MapLocationConnection() {}

// FUNCTION: 0x007F7AE0
MapLocation::MapLocation(unsigned int owner)
    : CGameObject(0x11, -1),
      ownerMapId(owner),
      type(0),
      terrain(0),
      state(0),
      lastState(0),
      x(0.0f),
      y(0.0f),
      name(LocString()),
      tooltip(LocString()),
      tag(ECBase::ECString()),
      areaTag(ECBase::ECString()),
      waypointOverride(ECBase::ECString()),
      recentlyActivated(false),
      activatedOnce(0),
      connections(0)
{
    AddNamedMember(L"Type", &type);
    AddNamedMember(L"State", &state);
    AddNamedMember(L"LastState", &lastState);
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Tooltip", &tooltip);
    AddNamedMember(L"X", &x);
    AddNamedMember(L"Y", &y);
    AddNamedMember(L"Tag", &tag);
    AddNamedMember(L"AreaTag", &areaTag);
    AddNamedMember(L"WaypointOverride", &waypointOverride);
    AddNamedMember(L"RecentlyActivated", &recentlyActivated);
}

// FUNCTION: 0x007F82C0
void MapLocation::AddConnection(int a, int b, int c)
{
    connections.push_back(MapLocationConnection(a, b, c));
}
