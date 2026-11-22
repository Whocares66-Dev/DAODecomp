#include <windows.h>
#include "Pathfinding/World.h"  // verified class header (tools/adopt.py)

namespace Pathfinding {

}

struct StampVec3 {
    float x;
    float y;
    float z;
    StampVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

class MovementParameters {
public:
    int moverId;
    float radius;
    float height;
    int modelLodLevel;
    StampVec3 stampPosition;
    int pad1C;
    StampVec3 unk20;
    int pad2C;
    int stampAreaId;
    int pad34, pad38, pad3C;
    bool stamped;
    bool pad41, pad42, pad43;
    float stampedRadius;
    void* stampRecord;
    unsigned char stampRecordSize;
    bool ghost;
    bool soft;

    MovementParameters();
    ~MovementParameters();
};

class MovementPath {
public:
    MovementPath(Pathfinding::World* w, MovementParameters* p);
    int p0, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15;
    int p16, p17, p18, p19, p20, p21, p22, p23, p24, p25, p26, p27, p28, p29, p30, p31;
    int p32, p33, p34, p35, p36, p37, p38, p39;
    void SetRadius(float r, int areaId);
    void Free();
    ~MovementPath();
};

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

class CCArea {
public:
    int IsLocationSafe(Vec4f* pos, MovementPath* path, bool flag);
};

class CClientExoApp {
public:
    int pad[0x118 / 4];
    Pathfinding::World* pathfindingWorld;
    unsigned GetAreaById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int type, int* out);
    int StackPushInteger(int value);
};

class Stub {
public:
    float x, y, z;
    int pad[0x14 / 4];
    int areaId;
    void NoOp();
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
void operator_delete(void* p);

class ScriptCommand {
public:
    int ISLOCATIONSAFE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065AF40
int ScriptCommand::ISLOCATIONSAFE(int, int)
{
    Stub* p = 0;
    int value = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (int*)&p) == 0)
        return -639;
    unsigned areaId = p->areaId;
    CCArea* area = (CCArea*)g_clientExoApp->GetAreaById(areaId);
    if (area != 0) {
        Vec4f pos;
        MovementParameters params;
        Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
        MovementPath path(world, &params);
        path.SetRadius(0.5f, -1);
        pos.x = p->x;
        pos.y = p->y;
        pos.z = p->z;
        value = area->IsLocationSafe(&pos, &path, false);
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    if (p != 0) {
        Stub* q = p;
        q->NoOp();
        operator_delete(q);
    }
    return 0;
}
