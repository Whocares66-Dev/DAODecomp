#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class EngineStructure {
public:
    virtual void vslot00(int flag);
};



// FUNCTION: 0x006D79E0
int ClientScriptCommand::ISEFFECTVALID(int commandId, int argumentCount)
{
    EngineStructure* obj = 0;
    if (g_VirtualMachine->StackPopEngineStructure(3, (void **)(int*)&obj) == 0)
        return -0x27f;
    int result = 1;
    if (obj == 0 || ((int*)obj)[9] == 0 || ((int*)obj)[0x12] == 1)
        result = 0;
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return -0x27e;
    if (obj != 0)
        obj->vslot00(1);
    return 0;
}
