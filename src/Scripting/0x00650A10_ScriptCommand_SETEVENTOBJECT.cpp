#include <windows.h>

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetObject(unsigned int index, int obj);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopInteger(unsigned int* value);
    int StackPopObject(int* value);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SETEVENTOBJECT(int, int);
};

// FUNCTION: 0x00650A10
int ScriptCommand::SETEVENTOBJECT(int, int)
{
    CDataArrays* pStack;
    unsigned int idx;
    int obj;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (int*)&pStack) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    pStack->SetObject(idx, obj);
    if (g_pVirtualMachine->StackPushEngineStructure(0, (int)pStack) == 0)
        return -638;
    delete pStack;
    return 0;
}
