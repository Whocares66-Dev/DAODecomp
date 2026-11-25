#include "CVirtualMachine.h"
#include <windows.h>

class EngineStructure {
public:
    virtual void vf0(int flags);
    char pad0[0x1c];
    int unk20;
};

class ScriptCommand {
public:
    int SETEVENTTYPE(int, int);
};

// FUNCTION: 0x006583F0
int ScriptCommand::SETEVENTTYPE(int, int)
{
    EngineStructure* obj;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)(int*)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (obj != 0)
        obj->unk20 = value;
    if (g_pVirtualMachine->StackPushEngineStructure(0, (void *)(int)obj) == 0)
        return -638;
    if (obj != 0)
        obj->vf0(1);
    return 0;
}
