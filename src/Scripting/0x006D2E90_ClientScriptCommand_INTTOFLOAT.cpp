#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



// FUNCTION: 0x006D2E90
int ClientScriptCommand::INTTOFLOAT(int commandId, int argumentCount)
{
    int v;
    int r = g_VirtualMachine->StackPopInteger(&v);
    if (r == 0)
        return -0x27f;
    float f = (float)v;
    r = g_VirtualMachine->StackPushFloat(f);
    return r != 0 ? 0 : -0x27e;
}
