#include <windows.h>
#include <xmmintrin.h>
#include "MovementParameters.h"
// MovementPath.h retains an older parameter record, as in MovementController.
#define MovementParameters MovementPathParameters
#include "MovementPath.h"  // verified class header (tools/adopt.py)
#undef MovementParameters

// Integer-backed lifetime storage avoids treating header padding as a character buffer.
template<class T> class ScopedStorage {
    int storage[sizeof(T)/sizeof(int)];
public:
    __forceinline ScopedStorage();
    __forceinline ~ScopedStorage() { get()->~T(); }
    __forceinline T* get() { return reinterpret_cast<T*>(storage); }
};

template<> __forceinline ScopedStorage<MovementParameters>::ScopedStorage()
{
    get()->MovementParameters::MovementParameters();
}

struct Vec3 { float x, y, z; };

struct __declspec(align(16)) Vec4 { float x, y, z, w; };

class Stub {
public:
    float x, y, z;
    int pad0[5];
    int areaId;
    void NoOp();
    ~Stub() { NoOp(); }
};

// Keep the caller's scoped Free() lifetime while using the verified path layout.
class ScopedMovementPath {
    int storage[sizeof(MovementPath)/sizeof(int)];
public:
    __forceinline ScopedMovementPath(Pathfinding::World* w, MovementParameters* p)
        { get()->MovementPath::MovementPath(w, reinterpret_cast<MovementPathParameters*>(p)); }
    __forceinline ~ScopedMovementPath() { get()->Free(); }
    __forceinline MovementPath* get() { return reinterpret_cast<MovementPath*>(storage); }
};

class CCArea {
public:
    int GetSafeLocation(Vec3* position, float maxRadius, MovementPath* path, int reachable, Vec4* out, bool snap, int creatureCheck, float minRadius);
};

class CClientExoApp {
public:
    char pad0[0x118];
    Pathfinding::World* pathfindingWorld;
    unsigned GetAreaById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETSAFELOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065B0D0
int ScriptCommand::GETSAFELOCATION(int, int)
{

    Stub* obj = 0;
    struct { Vec4 out; Vec3 pos; } locals;
    locals.out.x = 0.0f;
    locals.out.y = 0.0f;
    locals.out.z = 0.0f;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (int*)&obj) == 0)
        return -639;
    unsigned areaId = obj->areaId;
    CClientExoApp* app = g_clientExoApp;
    CCArea* area = (CCArea*)app->GetAreaById(areaId);
    if (area != 0) {
        ScopedStorage<MovementParameters> params;
        Pathfinding::World* world = g_clientExoApp->pathfindingWorld;
        ScopedMovementPath path(world, params.get());
        path.get()->SetRadius(0.5f, -1);
        locals.pos.x = obj->x;
        locals.pos.y = obj->y;
        locals.pos.z = obj->z;
        if (area->GetSafeLocation(&locals.pos, 20.0f, path.get(), 1, &locals.out, true, 0, 0.0f) == 0)
            _mm_store_ps((float*)obj, _mm_load_ps((float*)&locals.out));

    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, (int)obj) == 0)
        return -638;
    if (obj) delete obj;
    return 0;
}







