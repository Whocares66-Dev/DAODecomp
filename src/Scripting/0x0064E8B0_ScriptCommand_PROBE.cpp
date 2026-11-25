#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>





// FUNCTION: 0x0064E8B0
int ScriptCommand::PROBE(int, int)
{
    ECBase::ECString s;
    float f;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    return 0;
}
