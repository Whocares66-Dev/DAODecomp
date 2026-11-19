#include <windows.h>

class CVirtualMachine {
public:
    int StackPopFloat(float* value);
    int StackPushVector(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int VECTOR(int, int);
};

struct __declspec(align(16)) VecAligned {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x0064F0A0
int ScriptCommand::VECTOR(int, int)
{
    VecAligned v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&v.x) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&v.y) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&v.z) == 0)
        return -639;
    if (g_pVirtualMachine->StackPushVector((float*)&v) != 0)
        return 0;
    return -638;
}
