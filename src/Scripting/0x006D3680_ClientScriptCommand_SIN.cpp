#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <math.h>



// FUNCTION: 0x006D3680
int ClientScriptCommand::SIN(int commandId, int argumentCount)
{
    float buf[2];
    int r = g_VirtualMachine->StackPopFloat(&buf[0]);
    if (r == 0)
        return -0x27f;
    buf[1] = (float)sin((double)buf[0]);
    r = g_VirtualMachine->StackPushFloat(buf[1]);
    return r != 0 ? 0 : -0x27e;
}
