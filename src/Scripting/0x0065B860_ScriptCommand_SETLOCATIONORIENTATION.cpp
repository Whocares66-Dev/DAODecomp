#include <windows.h>
#include <xmmintrin.h>

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

struct EngineStructure {
    char pad0[0x10];
    __m128 orient;
    void NoOp();
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, EngineStructure** out);
    int StackPopVector(Vector3* v);
    int StackPushEngineStructure(int a, EngineStructure* b);
};

extern CVirtualMachine* g_pVirtualMachine;

void operator_delete(void* p);

class ScriptCommand {
public:
    int SETLOCATIONORIENTATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065B860
int ScriptCommand::SETLOCATIONORIENTATION(int, int)
{
    Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    EngineStructure* obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&v) == 0)
        return -639;
    Vector3 n;
    *(__m128*)&v = *(__m128*)Vector3::Normalized(&n, &v);
    obj->orient = *(__m128*)&v;
    if (g_pVirtualMachine->StackPushEngineStructure(1, obj) == 0)
        return -638;
    if (obj != 0) {
        EngineStructure* p = obj;
        p->NoOp();
        operator_delete(p);
    }
    return 0;
}
