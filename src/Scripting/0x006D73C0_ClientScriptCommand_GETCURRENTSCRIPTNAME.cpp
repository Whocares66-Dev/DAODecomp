#include <windows.h>

class CVirtualMachine {
public:
    int pad0[0x19];
    int stackIndex;   // +0x64
    int StackPushString(void* value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETCURRENTSCRIPTNAME(int commandId, int argumentCount);
};

// FUNCTION: 0x006D73C0
int ClientScriptCommand::GETCURRENTSCRIPTNAME(int commandId, int argumentCount)
{
    CVirtualMachine* vm = g_VirtualMachine;
    int idx = vm->stackIndex;
    char* slot = (char*)vm + idx * 0x240 + 0x288;
    int r = vm->StackPushString(slot);
    return r != 0 ? 0 : -0x27e;
}
