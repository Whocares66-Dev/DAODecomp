#include <windows.h>

class CVirtualMachine {
public:
    int pad0[0x19];
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_VirtualMachine;

class CClientVirtualMachineCommands {
public:
    static int __stdcall PopCreaturePropertyValue(void* out);
};

class ClientScriptCommand {
public:
    int GETCREATUREPROPERTY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9F50
int ClientScriptCommand::GETCREATUREPROPERTY(int commandId, int argumentCount)
{
    float value = -1.0f;
    int r = CClientVirtualMachineCommands::PopCreaturePropertyValue(&value);
    if (r != 0)
        return r;
    r = g_VirtualMachine->StackPushFloat(value);
    return r != 0 ? 0 : -0x27e;
}
