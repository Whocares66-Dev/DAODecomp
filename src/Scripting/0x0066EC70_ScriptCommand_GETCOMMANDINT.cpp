#include <windows.h>
#include "CommandPool.h"  // verified class header (tools/adopt.py)

class CDataArrays {
public:
    int GetInteger(unsigned int index);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopInteger(unsigned int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETCOMMANDINT(int, int);
};

// FUNCTION: 0x0066EC70
int ScriptCommand::GETCOMMANDINT(int, int)
{
    int value = 0;
    int cmd = 0;
    unsigned int idx = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, &cmd) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (cmd != 0)
        value = ((CDataArrays*)*(int*)(cmd + 4))->GetInteger(idx);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    typedef void (__thiscall *ReleaseCommandCall)(CommandPool*, void*);
    reinterpret_cast<ReleaseCommandCall>(&CommandPool::ReleaseCommand)((CommandPool*)this, &cmd);
    return 0;
}
