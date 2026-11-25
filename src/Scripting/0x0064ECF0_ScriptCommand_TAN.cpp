#include "CVirtualMachine.h"
#include <windows.h>
#include <math.h>

class ScriptCommand {
public:
    int TAN(int, int);
};

// FUNCTION: 0x0064ECF0
int ScriptCommand::TAN(int, int)
{
    float a;
    float b;
    if (g_pVirtualMachine->StackPopFloat(&a) == 0)
        return -639;
    b = tanf(a);
    if (g_pVirtualMachine->StackPushFloat(b) != 0)
        return 0;
    return -638;
}
