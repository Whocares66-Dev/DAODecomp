#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



// FUNCTION: 0x006D2950
int ClientScriptCommand::UNEQUIPITEM(int commandId, int parameterCount)
{
    void* obj;
    int r = g_VirtualMachine->StackPopObject((int *)&obj);
    return r != 0 ? 0 : -0x27f;
}
