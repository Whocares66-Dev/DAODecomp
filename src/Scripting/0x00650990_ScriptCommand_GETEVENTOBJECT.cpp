#include <windows.h>
#undef GetObject

class CDataArrays {
public:
    virtual ~CDataArrays();
    int GetObject(unsigned int index);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopInteger(unsigned int* value);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETEVENTOBJECT(int, int);
};

// FUNCTION: 0x00650990
int ScriptCommand::GETEVENTOBJECT(int, int)
{
    CDataArrays* pStack;
    unsigned int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (int*)&pStack) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    int obj = pStack->GetObject(idx);
    if (g_pVirtualMachine->StackPushObject(obj) == 0)
        return -638;
    delete pStack;
    return 0;
}
