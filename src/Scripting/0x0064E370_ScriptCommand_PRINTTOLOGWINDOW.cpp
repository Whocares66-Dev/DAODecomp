#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>





// FUNCTION: 0x0064E370
int ScriptCommand::PRINTTOLOGWINDOW(int, int argc)
{
    ECBase::ECString msg;
    if (g_pVirtualMachine->StackPopString(&msg) == 0)
        return -639;
    ECBase::ECString second;
    bool flag = true;
    if (argc >= 2) {
        if (g_pVirtualMachine->StackPopString(&second) == 0)
            return -639;
    }
    return 0;
}
