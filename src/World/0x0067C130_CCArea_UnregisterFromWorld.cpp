#include "Pathfinding/World.h"  // verified class header (tools/adopt.py)
namespace Pathfinding {

}

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

class Resources {
public:
    void Release();
};

class CClientExoApp {
public:
    int pad0[0x118 / 4];
    Pathfinding::World* pathfindingWorld;
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    int pad0[0x4 / 4];
    SmartData::Attribute attribute;
    char pad1[0x580 - 0x4 - sizeof(SmartData::Attribute)];
    Resources resources;
    void UnregisterFromWorld();
};

// FUNCTION: 0x0067C130
void CCArea::UnregisterFromWorld()
{
    Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
    if (world != 0) {
        unsigned int areaId = attribute.Get();
        world->RemoveAreaGrid(areaId);
    }
    resources.Release();
}
