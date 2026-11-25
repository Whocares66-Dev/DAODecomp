#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "ECBase/ECString.h"



// FUNCTION: 0x00655E90
int ScriptCommand::RESOURCETOSTRING(int, int)
{
    ECBase::ECString res;
    ECBase::ECString str;
    if (g_pVirtualMachine->StackPopResource(&res) == 0)
        return -639;
    str = res;
    if (g_pVirtualMachine->StackPushString(&str) == 0)
        return -638;
    return 0;
}
