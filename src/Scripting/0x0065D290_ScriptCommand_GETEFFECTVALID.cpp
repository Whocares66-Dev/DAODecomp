#include <windows.h>

class EngineStructure {
public:
    virtual void Release(int flags);
    int unk4[8];
    int unk24;
    int unk28[8];
    int unk48;
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETEFFECTVALID(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065D290
int ScriptCommand::GETEFFECTVALID(int, int)
{
    EngineStructure* p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (int*)&p) == 0)
        return -639;
    int r = 1;
    if (p == 0 || p->unk24 == 0 || p->unk48 == 1)
        r = 0;
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return -638;
    if (p != 0)
        p->Release(1);
    return 0;
}
