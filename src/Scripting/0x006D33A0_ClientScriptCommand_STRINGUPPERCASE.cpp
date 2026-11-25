#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include "ECBase/ECString.h"
#include <windows.h>



// FUNCTION: 0x006D33A0
int ClientScriptCommand::STRINGUPPERCASE(int id, int nArgs)
{
    ECBase::ECString src;
    ECBase::ECString dst;
    if (g_VirtualMachine->StackPopString(&src) == 0)
        return -639;
    if (id == 0x55)
        ((ECBase::ECString*)&src)->ToUpperAscii(dst);
    else if (id == 0x56)
        ((ECBase::ECString*)&src)->ToLowerAscii(dst);
    if (g_VirtualMachine->StackPushString(&dst) == 0)
        return -638;
    return 0;
}
