#include "SmartData/Attribute.h"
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
    int pad0;
    float GetGridClearance(int unused);
};

// FUNCTION: 0x0067C950
float CCArea::GetGridClearance(int unused)
{
    int areaId;
    areaId = ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this + 4))->Get();
    Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
    return world->GetClearance(&areaId);
}
