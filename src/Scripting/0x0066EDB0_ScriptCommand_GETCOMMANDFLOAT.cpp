#include "CVirtualMachine.h"
#include <windows.h>
#include "CommandPool.h"  // verified class header (tools/adopt.py)


struct EngineStructure {
    int unk0;
    CDataArrays* arrays;
};

class ScriptCommand : public CommandPool {
public:
    int GETCOMMANDFLOAT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066EDB0
int ScriptCommand::GETCOMMANDFLOAT(int, int)
{
    float result = 0.0f;
    EngineStructure* obj = 0;
    int index = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (void **)(int*)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    if (obj != 0)
        result = obj->arrays->GetFloat(index);
    if (g_pVirtualMachine->StackPushFloat(result) == 0)
        return -638;
    ((CommandPool*)(this))->ReleaseCommand(&obj);
    return 0;
}
