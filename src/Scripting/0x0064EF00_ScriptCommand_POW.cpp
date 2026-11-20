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
    int POW(int, int);
};

struct PowArgs {
    float first;
    float second;
};

// FUNCTION: 0x0064EF00
int ScriptCommand::POW(int, int)
{
    PowArgs a;
    if (g_pVirtualMachine->StackPopFloat(&a.first) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&a.second) == 0)
        return -639;
    float value;
    if (a.first != 0.0 || a.second >= 0.0) value = (float)pow(a.first, a.second); else value = 0.0;
    if (g_pVirtualMachine->StackPushFloat(value) != 0)
        return 0;
    return -638;
}
