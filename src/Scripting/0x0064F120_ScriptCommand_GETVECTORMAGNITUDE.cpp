#include <windows.h>
#include <math.h>

class CVirtualMachine {
public:
    int StackPopVector(float* value);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETVECTORMAGNITUDE(int, int);
};

struct __declspec(align(16)) VecAligned {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x0064F120
int ScriptCommand::GETVECTORMAGNITUDE(int, int)
{
    VecAligned v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float*)&v) == 0)
        return -639;
    float z = v.z;
    float y = v.y;
    float x = v.x;
    float d = sqrtf(x * x + y * y + z * z);
    return g_pVirtualMachine->StackPushFloat(d) != 0 ? 0 : -638;
}
