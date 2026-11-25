#include "CVirtualMachine.h"
#include <windows.h>
#include "CClientVirtualMachineCommands.h"  // verified class header (tools/adopt.py)



class ClientScriptCommand {
public:
    int GETCREATUREPROPERTY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9F50
int ClientScriptCommand::GETCREATUREPROPERTY(int commandId, int argumentCount)
{
    float value = -1.0f;
    int r = CClientVirtualMachineCommands::PopCreaturePropertyValue(&value);
    if (r != 0)
        return r;
    r = g_VirtualMachine->StackPushFloat(value);
    return r != 0 ? 0 : -0x27e;
}
