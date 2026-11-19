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
    int FABS(int, int);
};

// FUNCTION: 0x0064EBD0
int ScriptCommand::FABS(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return -639;
    float r = fabs(v);
    return g_pVirtualMachine->StackPushFloat(r) != 0 ? 0 : -638;
}
