#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void** out);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETPARTY(int, int);
};

// FUNCTION: 0x00651610
int ScriptCommand::GETPARTY(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int r = g_pVirtualMachine->StackPushObject(-1);
    return (r != 0) ? 0 : -638;
}
