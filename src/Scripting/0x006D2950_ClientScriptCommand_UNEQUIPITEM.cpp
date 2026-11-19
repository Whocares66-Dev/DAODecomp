#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int UNEQUIPITEM(int commandId, int parameterCount);
};

// FUNCTION: 0x006D2950
int ClientScriptCommand::UNEQUIPITEM(int commandId, int parameterCount)
{
    void* obj;
    int r = g_VirtualMachine->StackPopObject(&obj);
    return r != 0 ? 0 : -0x27f;
}
