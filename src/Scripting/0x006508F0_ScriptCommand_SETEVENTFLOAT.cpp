#include <windows.h>

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetFloat(unsigned int index, float value);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, CDataArrays** out);
    int StackPopInteger(unsigned int* value);
    int StackPopFloat(float* value);
    int StackPushEngineStructure(int a, CDataArrays* b);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SETEVENTFLOAT(int, int);
};

// FUNCTION: 0x006508F0
int ScriptCommand::SETEVENTFLOAT(int, int)
{
    CDataArrays* pCStack;
    unsigned int uStack;
    float fStack;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &pCStack) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&uStack) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&fStack) == 0)
        return -639;
    pCStack->SetFloat(uStack, fStack);
    if (g_pVirtualMachine->StackPushEngineStructure(0, pCStack) == 0)
        return -638;
    if (pCStack != 0)
        delete pCStack;
    return 0;
}
