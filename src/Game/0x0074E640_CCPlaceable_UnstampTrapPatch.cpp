#include "Pathfinding/World.h"  // verified class header (tools/adopt.py)
class CClientExoApp {
public:
    int pad0[0x118 / 4];
    Pathfinding::World* pathfindingWorld;
};

extern CClientExoApp* g_clientExoApp;

#include <CCPlaceable.h>

// FUNCTION: 0x0074E640
void CCPlaceable::UnstampTrapPatch()
{
    unsigned int idx = state;
    if (idx < walkPatches.count) {
        int* const volatile* slot = &((int**)walkPatches.data)[idx];
        int* piVar1 = *slot;
        if (piVar1 != 0) {
            void* patch = (void*)*piVar1;
            if (patch != 0) {
                g_clientExoApp->pathfindingWorld->StampPlaceablePatch(CGameObject_data.Get(), areaId, &position, &orientation, patch, 1);
            }
        }
    }
}
