namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk0;
};
}

namespace Pathfinding {
class World {
public:
    void StampPatch(unsigned int areaId, void* position, void* patch, void* facing, int extra, int mode);
};
}

class CClientExoApp {
public:
    char pad0[0x118];
    Pathfinding::World* pathfindingWorld;
};

extern CClientExoApp* g_clientExoApp;
extern int DAT_00C36E90;

// keeps its own CCPlaceable: C2440 '=' : cannot convert from 'int **' to 'int *'
class CCPlaceable {
public:
    char pad0[4];
    SmartData::Attribute attr;
    char pad1[0x120 - 8];
    int patch[4];
    int facing[4];
    char pad2[0x254 - 0x140];
    void* position;
    char pad3[0x638 - 0x258];
    unsigned char baseType;
    char pad4[0x66C - 0x639];
    int health;
    char pad5[0x690 - 0x670];
    int* walkPatches;
    unsigned int walkPatchCount;
    char pad6[0x6D8 - 0x698];
    unsigned char collisionMask;

    bool IsRemovedWhenDead();
    void ApplyWalkPatch(unsigned short param_1, int param_2);
};

// FUNCTION: 0x0074DBA0
void CCPlaceable::ApplyWalkPatch(unsigned short param_1, int param_2)
{
    unsigned int idx = param_1;
    if (idx < walkPatchCount && ((collisionMask & 1) == 0 || baseType == 1)) {
        if (health <= 0 && IsRemovedWhenDead())
            return;
        int* piVar2;
        if (idx >= walkPatchCount)
            piVar2 = &DAT_00C36E90;
        else
            piVar2 = walkPatches + idx;
        int* p = (int*)*piVar2;
        int extra;
        if (p != 0 && (extra = *p) != 0) {
            g_clientExoApp->pathfindingWorld->StampPatch(attr.Get(), position, patch, facing, extra, param_2);
        }
    }
}
