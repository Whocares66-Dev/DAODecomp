#include <windows.h>

class CScriptEvent {
public:
    CScriptEvent();
    virtual void Fire(int flag);
    int pad[7];
    int unk20;
    int unk24;
    int tail[10];
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int EVENT(int, int);
    int unk0;
    int mode;
    int unk8;
};

// FUNCTION: 0x006580D0
int ScriptCommand::EVENT(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CScriptEvent* ev = new CScriptEvent();
    ev->unk20 = value;
    ev->unk24 = this->unk8;
    if (g_pVirtualMachine->StackPushEngineStructure(0, (int)ev) == 0)
        return -638;
    ev->Fire(1);
    return 0;
}
