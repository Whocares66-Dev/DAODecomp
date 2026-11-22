#include <windows.h>
#include "CommandPool.h"  // verified class header (tools/adopt.py)

class CDataArrays {
public:
    float GetFloat(unsigned int index);
};

struct EngineStructure {
    int unk0;
    CDataArrays* arrays;
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopInteger(int* value);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand : public CommandPool {
public:
    int GETCOMMANDFLOAT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066EDB0
int ScriptCommand::GETCOMMANDFLOAT(int, int)
{
    float result = 0.0f;
    EngineStructure* obj = 0;
    int index = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, (int*)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -639;
    if (obj != 0)
        result = obj->arrays->GetFloat(index);
    if (g_pVirtualMachine->StackPushFloat(result) == 0)
        return -638;
    ((void (__thiscall*)(CommandPool*, void*))CommandPool::ReleaseCommand)(this, &obj);
    return 0;
}
