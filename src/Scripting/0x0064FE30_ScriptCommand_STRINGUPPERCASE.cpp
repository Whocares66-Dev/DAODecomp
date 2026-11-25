#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "ECBase/ECString.h"
#include <windows.h>



// FUNCTION: 0x0064FE30
int ScriptCommand::STRINGUPPERCASE(int, int)
{
    ECBase::ECString src;
    ECBase::ECString dst;
    if (g_pVirtualMachine->StackPopString(&src) == 0)
        return -639;
    ((ECBase::ECString*)&src)->ToUpperAscii(dst);
    if (g_pVirtualMachine->StackPushString(&dst) == 0)
        return -638;
    return 0;
}
