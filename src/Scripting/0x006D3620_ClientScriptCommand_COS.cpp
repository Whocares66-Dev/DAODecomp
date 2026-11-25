#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <math.h>



// FUNCTION: 0x006D3620
int ClientScriptCommand::COS(int commandId, int argumentCount)
{
    float v;
    int r = g_VirtualMachine->StackPopFloat(&v);
    if (r == 0)
        return -0x27f;
    float c = (float)cos((double)v);
    r = g_VirtualMachine->StackPushFloat(c);
    return r != 0 ? 0 : -0x27e;
}
