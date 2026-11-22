#include <windows.h>
#include "Pathfinding/World.h"  // verified class header (tools/adopt.py)
#include "MovementParameters.h"  // verified class header (tools/adopt.py)
// Isolate legacy helper declarations duplicated by the verified headers.
#define MovementParameters MovementPathParameters
#define Vector3 MovementPathVector3
#define PathFollower MovementPathFollower
#define Path MovementPathPlan
#define World MovementPathWorld
#pragma pack(push, 4)
#include "MovementPath.h"  // verified class header (tools/adopt.py)
#pragma pack(pop)
#undef World
#undef Path
#undef PathFollower
#undef Vector3
#undef MovementParameters

struct LocationStorageTag {};
__forceinline void* operator new(size_t, void* storage, LocationStorageTag) { return storage; }
// Keep the original stack storage and lifetime while using the verified types.
class LocationMovementParameters {
    void* storage[sizeof(MovementParameters) / sizeof(void*)];
public:
    __forceinline LocationMovementParameters() { new (storage, LocationStorageTag()) MovementParameters; }
    __forceinline ~LocationMovementParameters() { get()->~MovementParameters(); }
    __forceinline MovementParameters* get() { return (MovementParameters*)storage; }
};
class LocationMovementPath {
    void* storage[sizeof(MovementPath) / sizeof(void*)];
public:
    __forceinline LocationMovementPath(Pathfinding::World* world, MovementParameters* params) {
        new (storage, LocationStorageTag()) MovementPath((Pathfinding::MovementPathWorld*)world, (MovementPathParameters*)params);
    }
    __forceinline ~LocationMovementPath() { get()->Free(); }
    __forceinline MovementPath* get() { return (MovementPath*)storage; }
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
        LocationMovementParameters params;
        Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
        LocationMovementPath path(world, params.get());
        path.get()->SetRadius(0.5f, -1);
        pos.x = p->x;
        pos.y = p->y;
        pos.z = p->z;
        value = area->IsLocationSafe(&pos, path.get(), false);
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
