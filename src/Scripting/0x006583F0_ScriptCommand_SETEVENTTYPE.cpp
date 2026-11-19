#include <windows.h>

class EngineStructure {
public:
    virtual void vf0(int flags);
    char pad0[0x1c];
    int unk20;
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SETEVENTTYPE(int, int);
};

// FUNCTION: 0x006583F0
int ScriptCommand::SETEVENTTYPE(int, int)
{
    EngineStructure* obj;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (int*)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (obj != 0)
        obj->unk20 = value;
    if (g_pVirtualMachine->StackPushEngineStructure(0, (int)obj) == 0)
        return -638;
    if (obj != 0)
        obj->vf0(1);
    return 0;
}
