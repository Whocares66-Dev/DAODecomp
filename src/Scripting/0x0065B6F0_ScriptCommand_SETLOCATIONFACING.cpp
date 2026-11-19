#include <windows.h>
#include <xmmintrin.h>
#include <new>

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

struct EngineStructure {
    int pad0[4];
    Vec4f loc;
    ~EngineStructure();
};

class Vector3 {
public:
    static void FromAngle(float* out, float angle);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, EngineStructure** out);
    int StackPopFloat(float* out);
    int StackPushEngineStructure(int a, EngineStructure* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SETLOCATIONFACING(int, int);
};

// FUNCTION: 0x0065B6F0
int ScriptCommand::SETLOCATIONFACING(int, int)
{
    EngineStructure* obj = 0;
    float angle;
    Vec4f v;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return -639;
    Vector3::FromAngle(&v.x, angle);
    v.y = (float)((double)v.y * -1.0);
    *(__m128*)&obj->loc = *(__m128*)&v;
    if (g_pVirtualMachine->StackPushEngineStructure(1, obj) == 0)
        return -638;
    if (obj != 0)
        delete obj;
    return 0;
}
