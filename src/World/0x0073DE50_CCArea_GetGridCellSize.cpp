#include "SmartData/Attribute.h"
// Candidate for 0x0073DE50 CCArea::GetGridCellSize.

#include "Pathfinding/World.h"  // verified class header (tools/adopt.py)


namespace Pathfinding {

}

struct CClientExoApp {
    char pad0[0x118];
    Pathfinding::World* pathfindingWorld;
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    int pad0[1];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> field_0x4;
    float GetGridCellSize();
};

// FUNCTION: 0x0073DE50
float CCArea::GetGridCellSize()
{
    Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
    int areaId = field_0x4.Get();
    return world->GetCellSize(areaId);
}
