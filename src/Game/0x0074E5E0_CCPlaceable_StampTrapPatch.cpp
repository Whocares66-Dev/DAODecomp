namespace SmartData {
class Attribute {
public:
    void* Get();
    int unk0;
};
}

namespace Pathfinding {
class World {
public:
    void StampPlaceablePatch(int a1, int areaId, void* position, void* orientation, void* patch, int mode);
};
}

class CClientExoApp {
public:
    char pad0[0x118];
    Pathfinding::World* pathfindingWorld;
};

extern CClientExoApp* g_clientExoApp;

#define DAOH_HAS_SmartData_Attribute
#include <CCPlaceable.h>

// FUNCTION: 0x0074E5E0
void CCPlaceable::StampTrapPatch()
{
    if ((unsigned int)state < (unsigned int)walkCount) {
        int*& piVar1 = walkPatches[state];
        if (piVar1 != 0) {
            int* patch = (int*)*piVar1;
            if (patch != 0) {
                g_clientExoApp->pathfindingWorld->StampPlaceablePatch((int)attr.Get(), areaId, position, orientation, patch, 0);
            }
        }
    }
}
