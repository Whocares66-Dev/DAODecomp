#include <windows.h>

class CDataArrays {
public:
    virtual ~CDataArrays();
    int GetInteger(unsigned int index);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, CDataArrays** out);
    int StackPopInteger(unsigned int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETEVENTINTEGER(int, int);
};

// FUNCTION: 0x00650740
int ScriptCommand::GETEVENTINTEGER(int, int)
{
    CDataArrays* pCStack;
    unsigned int uStack;
    int iStack;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &pCStack) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&uStack) == 0)
        return -639;
    iStack = -1;
    if (pCStack != 0)
        iStack = pCStack->GetInteger(uStack);
    if (g_pVirtualMachine->StackPushInteger(iStack) == 0)
        return -638;
    if (pCStack != 0)
        delete pCStack;
    return 0;
}
