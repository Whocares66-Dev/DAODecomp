#include "ECBase/ECString.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>





// FUNCTION: 0x006692A0
int ScriptCommand::CHARTOINT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    int c = (unsigned short)*s.c_str();
    if (g_pVirtualMachine->StackPushInteger(c) == 0)
        return -638;
    return 0;
}
