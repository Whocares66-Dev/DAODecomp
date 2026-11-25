#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



#include "ClientScriptCommand.h"

// FUNCTION: 0x006D76A0
int ClientScriptCommand::ISSTRINGEMPTY(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -0x27f;
    CVirtualMachine* vm = g_VirtualMachine;
    int empty = s.size() == 0;
    if (vm->StackPushInteger(empty) == 0)
        return -0x27e;
    return 0;
}
