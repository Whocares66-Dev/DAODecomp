#include <windows.h>
#include <math.h>
#include <xmmintrin.h>
extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)

class CVirtualMachine {
public:
    int StackPushFloat(float value);
    int StackPopEngineStructure(int a, int* out);
};

class Stub {
public:
    float x;
    float y;
    float z;
    int pad[5];
    int area;
    ~Stub();
};

extern CVirtualMachine* g_pVirtualMachine;

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

class ScriptCommand {
public:
    int GETDISTANCEBETWEENLOCATIONS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00655B70
int ScriptCommand::GETDISTANCEBETWEENLOCATIONS(int, int)
{
    struct {
        Vec4 vb;
        Vec4 va;
    } p;
    Stub* a;
    Stub* b;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (int*)&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (int*)&b) == 0)
        return -639;
    float d = -1.0f;
    if (a->area == b->area)
    {
        p.va.x = a->x;
        p.va.y = a->y;
        p.va.z = a->z;
        float bx = b->x;
        _WriteBarrier();
        __m128 m1 = _mm_load_ps(&p.va.x);
        p.vb.x = bx;
        p.vb.y = b->y;
        p.vb.z = b->z;
        _mm_store_ps(&p.va.x, _mm_sub_ps(_mm_load_ps(&p.vb.x), m1));
        d = sqrtf(p.va.y * p.va.y + p.va.x * p.va.x + p.va.z * p.va.z);
    }
    if (g_pVirtualMachine->StackPushFloat(d) == 0)
        return -638;
    delete a;
    delete b;
    return 0;
}
