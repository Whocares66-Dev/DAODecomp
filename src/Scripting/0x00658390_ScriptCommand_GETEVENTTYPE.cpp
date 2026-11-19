#include <windows.h>

class EngineStruct {
public:
    virtual void Release(int flag);
    int pad[7];
    int unk20;
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
    int StackPopEngineStructure(int kind, EngineStruct** out);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETEVENTTYPE(int, int);
};

// FUNCTION: 0x00658390
int ScriptCommand::GETEVENTTYPE(int, int)
{
    EngineStruct* s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &s) == 0)
        return -639;
    int v = 0;
    if (s != 0)
        v = s->unk20;
    if (g_pVirtualMachine->StackPushInteger(v) == 0)
        return -638;
    if (s != 0)
        s->Release(1);
    return 0;
}
