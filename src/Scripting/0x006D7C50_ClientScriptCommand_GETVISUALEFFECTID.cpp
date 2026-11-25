#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CDataArrays {
public:
    char pad0[0x24];
    int kind;
    int GetInteger(unsigned int index);
};



// FUNCTION: 0x006D7C50
int ClientScriptCommand::GETVISUALEFFECTID(int commandId, int argumentCount)
{
    CDataArrays* arr = 0;
    int val = 0;
    if (g_VirtualMachine->StackPopEngineStructure(3, (void **)&arr) == 0)
        return -0x27f;
    if (arr != 0 && arr->kind == 4)
        val = arr->GetInteger(0);
    int r = g_VirtualMachine->StackPushInteger(val);
    return r != 0 ? 0 : -0x27e;
}
