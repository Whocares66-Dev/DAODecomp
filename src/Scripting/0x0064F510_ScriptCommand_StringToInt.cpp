#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "ECBase/ECString.h"
#include <windows.h>


// FUNCTION: 0x0064F510
int ScriptCommand::StringToInt(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    int v = ((ECBase::ECString*)&s)->WideToLongSigned();
    if (g_pVirtualMachine->StackPushInteger(v) == 0)
        return -638;
    return 0;
}
