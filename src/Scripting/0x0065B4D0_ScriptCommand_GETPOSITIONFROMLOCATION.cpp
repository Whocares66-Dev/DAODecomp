#include <windows.h>
#include <xmmintrin.h>

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPushVector(float* v);
};

extern CVirtualMachine* g_pVirtualMachine;

class Stub {
public:
    void NoOp();
};

void operator_delete(void* p);

class ScriptCommand {
public:
    int GETPOSITIONFROMLOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065B4D0
int ScriptCommand::GETPOSITIONFROMLOCATION(int, int)
{
    float* src = 0;
    Vec4 out;
    Vec4 tmp;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (int*)&src) == 0)
        return -639;
    tmp.x = src[0];
    tmp.y = src[1];
    tmp.z = src[2];
    *(__m128*)&out = *(__m128*)&tmp;
    if (g_pVirtualMachine->StackPushVector((float*)&out) == 0)
        return -638;
    if (src != 0) {
        Stub* s = (Stub*)src;
        s->NoOp();
        operator_delete(s);
    }
    return 0;
}
