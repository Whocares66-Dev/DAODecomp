#include "CVirtualMachine.h"

class ScriptCommand {
public:
    int GETDEBUGHELPERSENABLED(int, int);
};

// FUNCTION: 0x00653C30
int ScriptCommand::GETDEBUGHELPERSENABLED(int, int)
{
    int iVar1 = g_pVirtualMachine->StackPushInteger(0);
    return iVar1 != 0 ? 0 : -638;
}
