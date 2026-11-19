#include <windows.h>

class EngineStructure {
public:
    virtual ~EngineStructure() {}
    char pad0[0x28 - 4];
    int objectId;
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int type, EngineStructure** out);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETEVENTTARGET(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00659030
int ScriptCommand::GETEVENTTARGET(int, int)
{
    EngineStructure* s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &s) == 0)
        return -639;
    int id = s->objectId;
    if (g_pVirtualMachine->StackPushObject(id) == 0)
        return -638;
    if (s != 0)
        delete s;
    return 0;
}
