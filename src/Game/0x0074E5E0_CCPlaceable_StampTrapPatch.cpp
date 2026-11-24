#include "Pathfinding/World.h"  // verified class header (tools/adopt.py)
class CClientExoApp {
public:
    char pad0[0x118];
    Pathfinding::World* pathfindingWorld;
};

extern CClientExoApp* g_clientExoApp;

#include <CCPlaceable.h>

// FUNCTION: 0x0074E5E0
void CCPlaceable::StampTrapPatch()
{
    if ((unsigned int)state < (unsigned int)walkPatches.count) {
        int*& piVar1 = ((int**)walkPatches.data)[state];
        if (piVar1 != 0) {
            int* patch = (int*)*piVar1;
            if (patch != 0) {
                g_clientExoApp->pathfindingWorld->StampPlaceablePatch((int)CGameObject_data.Get(), areaId, &position, &orientation, patch, 0);
            }
        }
    }
}
