#include <windows.h>
#include <math.h>

class CVirtualMachine {
public:
    int StackPopFloat(float* value);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int LOG(int, int);
};

// FUNCTION: 0x0064EE90
int ScriptCommand::LOG(int, int)
{
    float r;
    float x;
    if (g_pVirtualMachine->StackPopFloat(&x) == 0)
        return -639;
    r = 0.0f;
    if (x > 0.0f)
    {
        r = (float)log(x);
    }
    return g_pVirtualMachine->StackPushFloat(r) != 0 ? 0 : -638;
}
