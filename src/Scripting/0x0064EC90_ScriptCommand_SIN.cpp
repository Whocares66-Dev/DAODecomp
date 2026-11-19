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
    int SIN(int, int);
};

// FUNCTION: 0x0064EC90
int ScriptCommand::SIN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return -639;
    float result = (float)sin((double)value);
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return -638;
}
