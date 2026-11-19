#include <windows.h>

class CVirtualMachine {
public:
    int StackPopEngineStructure(int type, int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int ISCOMMANDPLAYERISSUED(int, int);
};

// FUNCTION: 0x00651090
int ScriptCommand::ISCOMMANDPLAYERISSUED(int, int)
{
    int obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, &obj) == 0)
        return -639;
    int value = 0;
    if (obj != 0)
        value = *(int*)(obj + 0x10);
    int ok = g_pVirtualMachine->StackPushInteger(value);
    return ok ? 0 : -638;
}
