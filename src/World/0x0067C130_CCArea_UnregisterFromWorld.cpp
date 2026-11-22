// Keep the compiler STL string distinct from Resources.h's legacy declaration.
#define wstring NativeWString
#include "Pathfinding/World.h"  // verified class header (tools/adopt.py)
#undef wstring
#include "Resources.h"  // verified class header (tools/adopt.py)
namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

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
    Pathfinding::World* world = *reinterpret_cast<Pathfinding::World**>(reinterpret_cast<char*>(g_clientExoApp) + 0x118);
    if (world != 0) {
        unsigned int areaId = attribute.Get();
        world->RemoveAreaGrid(areaId);
    }
    resources.Release();
}
