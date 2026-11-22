#include <windows.h>
#include "CommandPool.h"  // verified class header (tools/adopt.py)

class CDataArrays {
public:
    void SetObject(int index, int obj);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopObject(int* out);
    int StackPopInteger(int* out);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SETCOMMANDOBJECT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066EFC0
int ScriptCommand::SETCOMMANDOBJECT(int, int)
{
    int local_c = 0;
    int local_4 = 0;
    int local_8 = -1;
    if (g_pVirtualMachine->StackPopEngineStructure(2, &local_c) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&local_8) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&local_4) == 0)
        return -639;
    if (local_c != 0) {
        CDataArrays* arr = *(CDataArrays**)(local_c + 4);
        arr->SetObject(local_4, local_8);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, local_c) == 0)
        return -638;
    typedef void (__thiscall *ReleaseCommandFn)(CommandPool*, void*);
    reinterpret_cast<ReleaseCommandFn>(&CommandPool::ReleaseCommand)((CommandPool*)this, &local_c);
    return 0;
}
