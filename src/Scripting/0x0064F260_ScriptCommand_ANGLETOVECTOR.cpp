#include <windows.h>
#include <dao_x87.h>
#include <xmmintrin.h>

class CVirtualMachine {
public:
    int StackPopFloat(float* value);
    int StackPushVector(float* v);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int ANGLETOVECTOR(int, int);
};

struct __declspec(align(16)) VecAligned {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x0064F260
int ScriptCommand::ANGLETOVECTOR(int, int)
{
    float angle;
    float s;
    float c;
    float rad;
    VecAligned v;
    VecAligned t;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return -639;
    rad = (float)((double)(-angle) * 0.017453279346227646);
    DAO_SinCos(rad, &s, &c);
    t.x = s;
    t.y = c;
    t.z = 0.0f;
    *(__m128*)&v = *(__m128*)&t;
    if (g_pVirtualMachine->StackPushVector((float*)&v) != 0)
        return 0;
    return -638;
}
