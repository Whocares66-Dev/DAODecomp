#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

DWORD FUN_0041E870();



// FUNCTION: 0x0064E960
int ScriptCommand::GETLOWRESTIMER(int, int)
{
    DWORD t = FUN_0041E870();
    int r = g_pVirtualMachine->StackPushInteger((int)t);
    return (r != 0) ? 0 : -638;
}
