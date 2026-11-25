#include "CVirtualMachine.h"
#include <windows.h>

class CDataArrays {
public:
    virtual ~CDataArrays();
    float GetFloat(unsigned int index);
};

class ScriptCommand {
public:
    int GETEVENTFLOAT(int, int);
};

// FUNCTION: 0x00650860
int ScriptCommand::GETEVENTFLOAT(int, int)
{
    CDataArrays* pCStack;
    int uStack;
    float fStack;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&pCStack) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&uStack) == 0)
        return -639;
    fStack = pCStack->GetFloat(uStack);
    if (g_pVirtualMachine->StackPushFloat(fStack) == 0)
        return -638;
    if (pCStack != 0)
        delete pCStack;
    return 0;
}
