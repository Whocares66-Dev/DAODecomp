#include <windows.h>

__declspec(align(16)) struct Vec3f {
    float x;
    float y;
    float z;
};

class CVirtualMachine {
public:
    int StackPopVector(Vec3f* v);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int ISVECTOREMPTY(int, int);
};

// FUNCTION: 0x0064F010
int ScriptCommand::ISVECTOREMPTY(int, int)
{
    Vec3f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector(&v) == 0)
        return -639;
    int empty = 0;
    if (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f)
        empty = 1;
    if (g_pVirtualMachine->StackPushInteger(empty) != 0)
        return 0;
    return -638;
}
