#include <windows.h>
#include <stdlib.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int ABS(int, int);
};

// FUNCTION: 0x0064EB80
int ScriptCommand::ABS(int, int)
{
    int v;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    int r = g_pVirtualMachine->StackPushInteger(abs(v));
    return (r != 0) ? 0 : -638;
}
