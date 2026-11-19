namespace Pathfinding {
class World {
public:
    void StampPlaceablePatch(int a1, int areaId, void* position, void* orientation, void* patch, int mode);
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
    int unk0;
};
}

class CClientExoApp {
public:
    int pad0[0x118 / 4];
    Pathfinding::World* pathfindingWorld;
};

extern CClientExoApp* g_clientExoApp;

#define DAOH_HAS_SmartData_Attribute
#include <CCPlaceable.h>

// FUNCTION: 0x0074E640
void CCPlaceable::UnstampTrapPatch()
{
    unsigned int idx = state;
    if (idx < walkPatchCount) {
        int* const volatile* slot = &walkPatches[idx];
        int* piVar1 = *slot;
        if (piVar1 != 0) {
            void* patch = (void*)*piVar1;
            if (patch != 0) {
                g_clientExoApp->pathfindingWorld->StampPlaceablePatch(attr.Get(), areaId, position, orientation, patch, 1);
            }
        }
    }
}
