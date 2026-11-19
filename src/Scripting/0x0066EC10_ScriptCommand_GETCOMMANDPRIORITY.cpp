#include <windows.h>

class CommandPool {
public:
    void ReleaseCommand(void* command);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int type, int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETCOMMANDPRIORITY(int, int);
};

// FUNCTION: 0x0066EC10
int ScriptCommand::GETCOMMANDPRIORITY(int, int)
{
    int cmd = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, &cmd) == 0)
        return -639;
    if (g_pVirtualMachine->StackPushInteger(0) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand(&cmd);
    return 0;
}
