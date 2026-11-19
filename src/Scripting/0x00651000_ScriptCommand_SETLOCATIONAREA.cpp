#include <windows.h>

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopObject(int* out);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class EngineStructure {
public:
    int pad[8];
    int unk20;
    ~EngineStructure();
};

class ScriptCommand {
public:
    int SETLOCATIONAREA(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00651000
int ScriptCommand::SETLOCATIONAREA(int, int)
{
    EngineStructure* obj = 0;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (int*)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return -639;
    obj->unk20 = value;
    if (g_pVirtualMachine->StackPushEngineStructure(1, (int)obj) == 0)
        return -638;
    if (obj != 0)
        delete obj;
    return 0;
}
