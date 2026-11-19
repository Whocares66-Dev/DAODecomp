#include <windows.h>

DWORD FUN_0041E870();

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETLOWRESTIMER(int, int);
};

// FUNCTION: 0x0064E960
int ScriptCommand::GETLOWRESTIMER(int, int)
{
    DWORD t = FUN_0041E870();
    int r = g_pVirtualMachine->StackPushInteger((int)t);
    return (r != 0) ? 0 : -638;
}
