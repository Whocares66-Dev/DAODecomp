#include <windows.h>
#include <xmmintrin.h>

struct __declspec(align(16)) VecAligned {
    float x;
    float y;
    float z;
    float w;
};

class Vector3 {
public:
    static Vector3* Normalized(Vector3* __restrict out, const Vector3* v);
    float x, y, z;
};

class CVirtualMachine {
public:
    int StackPopVector(float* v);
    int StackPushVector(float* v);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETVECTORNORMALIZE(int, int);
};

// FUNCTION: 0x0064F1B0
int ScriptCommand::GETVECTORNORMALIZE(int, int)
{
    VecAligned in;
    VecAligned out;
    VecAligned tmp;
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = 0.0f;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float*)&in) == 0)
        return -639;
    if (in.x != 0.0f && in.y != 0.0f && in.z != 0.0f) {
        Vector3* r = Vector3::Normalized((Vector3*)&tmp, (const Vector3*)&in);
        *(__m128*)&out = *(__m128*)r;
    }
    return g_pVirtualMachine->StackPushVector((float*)&out) != 0 ? 0 : -638;
}
