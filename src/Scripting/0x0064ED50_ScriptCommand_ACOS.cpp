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
    int ACOS(int, int);
};

// FUNCTION: 0x0064ED50
int ScriptCommand::ACOS(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return -639;
    float result = (float)acos(value);
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : -638;
}
