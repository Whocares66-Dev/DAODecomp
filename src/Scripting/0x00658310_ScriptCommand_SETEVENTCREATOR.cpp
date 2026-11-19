#include <windows.h>

class EngineStructure {
public:
    virtual void Release(int);
    int pad[8];
    int unk24;
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, EngineStructure** out);
    int StackPopObject(int* value);
    int StackPushEngineStructure(int a, EngineStructure* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SETEVENTCREATOR(int, int);
};

// FUNCTION: 0x00658310
int ScriptCommand::SETEVENTCREATOR(int, int)
{
    EngineStructure* obj;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return -639;
    if (obj != 0)
        obj->unk24 = value;
    if (g_pVirtualMachine->StackPushEngineStructure(0, obj) == 0)
        return -638;
    if (obj != 0)
        obj->Release(1);
    return 0;
}
