#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <math.h>



// FUNCTION: 0x006D5A40
int ClientScriptCommand::SQRT(int commandId, int argumentCount)
{
    float value;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return -639;
    float result;
    if (value > 0.0f)
        result = (float)sqrt(value);
    else
        result = 0.0f;
    return g_VirtualMachine->StackPushFloat(result) != 0 ? 0 : -638;
}
