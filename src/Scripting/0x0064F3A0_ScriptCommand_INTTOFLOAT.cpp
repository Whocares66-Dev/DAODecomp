#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int INTTOFLOAT(int, int);
};

// FUNCTION: 0x0064F3A0
int ScriptCommand::INTTOFLOAT(int, int)
{
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    float f = (float)v;
    int r = g_pVirtualMachine->StackPushFloat(f);
    return (r != 0) ? 0 : -638;
}
