#include "CVirtualMachine.h"
#include <windows.h>
#include "CommandPool.h"  // verified class header (tools/adopt.py)

class ScriptCommand {
public:
    int GETCOMMANDINT(int, int);
};

// FUNCTION: 0x0066EC70
int ScriptCommand::GETCOMMANDINT(int, int)
{
    int value = 0;
    int cmd = 0;
    int idx = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&cmd) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (cmd != 0)
        value = ((CDataArrays*)*(int*)(cmd + 4))->GetInteger(idx);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    typedef void (__thiscall *ReleaseCommandCall)(CommandPool*, void*);
    ((CommandPool*)((CommandPool*)this))->ReleaseCommand(&cmd);
    return 0;
}
