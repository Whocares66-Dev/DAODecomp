#include <windows.h>
#include "CommandPool.h"  // verified class header (tools/adopt.py)


class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopInteger(unsigned int* value);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand : public CommandPool {
public:
    int GETCOMMANDOBJECT(int, int);
    int unk0;
    int mode;
};

struct EngineStruct {
    char pad0[4];
    CDataArrays* arrays;
};

// FUNCTION: 0x0066EF20
int ScriptCommand::GETCOMMANDOBJECT(int, int)
{
    EngineStruct* local8 = 0;
    unsigned int local4 = 0;
    int value = -1;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (int*)&local8) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&local4) == 0)
        return -639;
    if (local8 != 0)
        value = local8->arrays->GetObject(local4);
    if (g_pVirtualMachine->StackPushObject(value) == 0)
        return -638;
    typedef void (__thiscall *ReleaseFunction)(CommandPool*, void*);
    reinterpret_cast<ReleaseFunction>(&CommandPool::ReleaseCommand)(this, &local8);
    return 0;
}
