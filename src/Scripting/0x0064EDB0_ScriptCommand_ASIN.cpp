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
    int ASIN(int, int);
};

// FUNCTION: 0x0064EDB0
int ScriptCommand::ASIN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return -639;
    float result = (float)asin((float)(value * 0.017453279346227646));
    return g_pVirtualMachine->StackPushFloat(result) != 0 ? 0 : -638;
}
