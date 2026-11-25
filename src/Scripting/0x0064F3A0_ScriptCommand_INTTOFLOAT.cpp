#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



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
