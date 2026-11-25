#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>





// FUNCTION: 0x00654D40
int ScriptCommand::GETCURRENTSCRIPTNAME(int, int)
{
    ECBase::ECString* n = &g_pVirtualMachine->scripts[g_pVirtualMachine->nestingLevel].name; int r = g_pVirtualMachine->StackPushString(n);
    return (r != 0) ? 0 : -638;
}
