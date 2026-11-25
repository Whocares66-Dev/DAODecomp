#include "CVirtualMachine.h"
#include <windows.h>

class EngineStructure {
public:
    virtual void vf00(int flags);
    int unk04[7];
    int field20;
};

class ScriptCommand {
public:
    int ISEVENTVALID(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006581B0
int ScriptCommand::ISEVENTVALID(int, int)
{
    EngineStructure* obj;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&obj) == 0)
        return -639;
    int r = 0;
    if (obj != 0 && obj->field20 != 0)
        r = 1;
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return -638;
    if (obj != 0)
        obj->vf00(1);
    return 0;
}
