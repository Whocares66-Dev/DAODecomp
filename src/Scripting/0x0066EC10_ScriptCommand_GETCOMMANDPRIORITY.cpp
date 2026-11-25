#include "CVirtualMachine.h"
#include <windows.h>
#include "CommandPool.h"  // verified class header (tools/adopt.py)

class ScriptCommand {
public:
    int GETCOMMANDPRIORITY(int, int);
};

// FUNCTION: 0x0066EC10
int ScriptCommand::GETCOMMANDPRIORITY(int, int)
{
    int cmd = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&cmd) == 0)
        return -639;
    if (g_pVirtualMachine->StackPushInteger(0) == 0)
        return -638;
    typedef void (__thiscall *ReleaseCommandCall)(CommandPool*, void*);
    ((CommandPool*)((CommandPool*)this))->ReleaseCommand(&cmd);
    return 0;
}
