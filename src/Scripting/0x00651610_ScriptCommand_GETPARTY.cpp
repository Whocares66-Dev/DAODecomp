#include "CVirtualMachine.h"
#include <windows.h>

class ScriptCommand {
public:
    int GETPARTY(int, int);
};

// FUNCTION: 0x00651610
int ScriptCommand::GETPARTY(int, int)
{
    void* obj;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    int r = g_pVirtualMachine->StackPushObject(-1);
    return (r != 0) ? 0 : -638;
}
