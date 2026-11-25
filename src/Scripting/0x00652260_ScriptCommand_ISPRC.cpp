#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>





// FUNCTION: 0x00652260
int ScriptCommand::ISPRC(int, int)
{
    ECBase::ECString s;
    int v = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    if (g_pVirtualMachine->StackPushInteger(0) == 0)
        return -638;
    return 0;
}
