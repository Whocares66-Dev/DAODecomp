#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopVector(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int PRINTVECTOR(int, int);
};

struct __declspec(align(16)) VecAligned {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x0064E1F0
int ScriptCommand::PRINTVECTOR(int, int)
{
    VecAligned v;
    int flag;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector((float*)&v) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) != 0)
        return 0;
    return -639;
}
