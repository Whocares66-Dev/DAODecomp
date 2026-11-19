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

class CCPlaceable {
public:
    char pad0[4];
    SmartData::Attribute attr;
    int pad1[(0x120 - 8) / 4];
    int position[4];
    int orientation[4];
    int pad2[(0x254 - 0x140) / 4];
    int areaId;
    int pad3[(0x658 - 0x258) / 4];
    unsigned short state;
    char pad4[0x690 - 0x65A];
    int** walkPatches;
    unsigned int walkPatchCount;
    void UnstampTrapPatch();
};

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
