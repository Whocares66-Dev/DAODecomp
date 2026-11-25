#include "CVirtualMachine.h"
#include <windows.h>

class EngineStructure {
public:
    int pad[8];
    int unk20;
    ~EngineStructure();
};

class ScriptCommand {
public:
    int SETLOCATIONAREA(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00651000
int ScriptCommand::SETLOCATIONAREA(int, int)
{
    EngineStructure* obj = 0;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)(int*)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return -639;
    obj->unk20 = value;
    if (g_pVirtualMachine->StackPushEngineStructure(1, (void *)(int)obj) == 0)
        return -638;
    if (obj != 0)
        delete obj;
    return 0;
}
