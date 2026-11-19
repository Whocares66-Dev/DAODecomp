#include <windows.h>
#include <xmmintrin.h>

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopVector(float* v);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class Stub {
public:
    void NoOp();
};

void __cdecl operator_delete(void* p);

class ScriptCommand {
public:
    int SETLOCATIONPOSITION(int, int);
};

// FUNCTION: 0x0065B580
int ScriptCommand::SETLOCATIONPOSITION(int, int)
{
    Vec4 v;
    float* p = 0;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (int*)&p) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector((float*)&v) == 0)
        return -639;
    *(__m128*)p = *(__m128*)&v;
    if (g_pVirtualMachine->StackPushEngineStructure(1, (int)p) == 0)
        return -638;
    if (p != 0) {
        float* q = p;
        ((Stub*)p)->NoOp();
        operator_delete(q);
    }
    return 0;
}
