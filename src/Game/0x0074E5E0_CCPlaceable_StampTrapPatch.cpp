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

class CCPlaceable {
public:
    int pad0;
    SmartData::Attribute attr;
    int pad1[(0x120 - 0x8) / 4];
    int position[0x10 / 4];
    int orientation[0x10 / 4];
    int pad2[(0x254 - 0x140) / 4];
    int areaId;
    int pad3[(0x658 - 0x258) / 4];
    unsigned short state;
    unsigned short pad4;
    int pad5[(0x690 - 0x65C) / 4];
    int** walkPatches;
    int walkCount;
    void StampTrapPatch();
};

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
