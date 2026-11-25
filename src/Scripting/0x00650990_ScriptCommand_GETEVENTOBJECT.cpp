#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#undef GetObject

#include "CDataArrays.h"




// FUNCTION: 0x00650990
int ScriptCommand::GETEVENTOBJECT(int, int)
{
    CDataArrays* pStack;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)(int*)&pStack) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    int obj = pStack->GetObject(idx);
    if (g_pVirtualMachine->StackPushObject(obj) == 0)
        return -638;
    delete pStack;
    return 0;
}
