#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

int __stdcall GetCreatureProperty(float* value);



// FUNCTION: 0x0066D0A0
int ScriptCommand::GETCREATUREATTRIBUTE(int, int)
{
    float value = -1.0f;
    int status = GetCreatureProperty(&value);
    if (status == 0) {
        int v = (int)value;
        int r = g_pVirtualMachine->StackPushInteger(v);
        return (r != 0) ? 0 : -638;
    }
    return status;
}
