#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <math.h>



// FUNCTION: 0x0064EBD0
int ScriptCommand::FABS(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return -639;
    float r = fabs(v);
    return g_pVirtualMachine->StackPushFloat(r) != 0 ? 0 : -638;
}
