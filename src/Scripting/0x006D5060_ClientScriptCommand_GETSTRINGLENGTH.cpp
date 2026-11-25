#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



#include "ClientScriptCommand.h"

// FUNCTION: 0x006D5060
int ClientScriptCommand::GETSTRINGLENGTH(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPushInteger(s.size()) == 0)
        return -0x27e;
    return 0;
}
