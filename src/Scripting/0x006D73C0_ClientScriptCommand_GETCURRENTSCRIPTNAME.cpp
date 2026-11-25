#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>





// FUNCTION: 0x006D73C0
int ClientScriptCommand::GETCURRENTSCRIPTNAME(int commandId, int argumentCount)
{
    CVirtualMachine* vm = g_VirtualMachine;
    ECBase::ECString* n = &vm->scripts[vm->nestingLevel].name; int r = vm->StackPushString(n);
    return r != 0 ? 0 : -0x27e;
}
