#include <windows.h>

class EngineObj {
public:
    virtual void vf0(int flag);
    char pad0[0x20];
    int unk24;
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, EngineObj** out);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETEVENTCREATOR(int, int);
};

// FUNCTION: 0x006582A0
int ScriptCommand::GETEVENTCREATOR(int, int)
{
    EngineObj* obj = 0;
    int id = -1;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &obj) == 0)
        return 0xfffffd81;
    if (obj != 0)
        id = obj->unk24;
    if (g_pVirtualMachine->StackPushObject(id) == 0)
        return 0xfffffd82;
    if (obj != 0)
        obj->vf0(1);
    return 0;
}
