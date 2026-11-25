#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "CommandPool.h"  // verified class header (tools/adopt.py)


class EngineStructure {
public:
    int unk0;
    CDataArrays* data;
};




// FUNCTION: 0x0066EE60
int ScriptCommand::SETCOMMANDFLOAT(int, int)
{
    EngineStructure* cs;
    float f;
    int idx;
    f = 0.0f;
    cs = 0;
    idx = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)&cs) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (cs != 0)
        cs->data->SetFloat(idx, f);
    if (g_pVirtualMachine->StackPushEngineStructure(2, cs) == 0)
        return -638;
    reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&cs);
    return 0;
}
