namespace Pathfinding {
class World {
public:
    float GetCellHeight(int areaId, void* position);
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CClientExoApp {
public:
    char pad0[0x118];
    Pathfinding::World* pathfindingWorld;
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    int pad0;
    SmartData::Attribute field_0x4;
    float GetGridHeightAt(void* position);
};

// FUNCTION: 0x0073DE20
float CCArea::GetGridHeightAt(void* position)
{
    Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
    int areaId = field_0x4.Get();
    return world->GetCellHeight(areaId, position);
}
