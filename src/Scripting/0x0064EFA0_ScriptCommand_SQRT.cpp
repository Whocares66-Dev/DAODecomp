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
    int SQRT(int, int);
};

// FUNCTION: 0x0064EFA0
int ScriptCommand::SQRT(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return -639;
    float result;
    if (value > 0.0f) {
        result = (float)sqrt(value);
    } else
        result = 0.0f;
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return -638;
}
