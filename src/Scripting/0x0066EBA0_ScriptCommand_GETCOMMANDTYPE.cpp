#include <windows.h>

class CVirtualMachine {
public:
    int StackPopEngineStructure(int type, int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CommandPool {
public:
    void ReleaseCommand(void* command);
};

class ScriptCommand {
public:
    int GETCOMMANDTYPE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066EBA0
int ScriptCommand::GETCOMMANDTYPE(int, int)
{
    int cmd = 0;
    unsigned char type = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, &cmd) == 0)
        return -639;
    if (cmd != 0)
        type = *(unsigned char*)(cmd + 2);
    if (g_pVirtualMachine->StackPushInteger(type) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand((void*)&cmd);
    return 0;
}
