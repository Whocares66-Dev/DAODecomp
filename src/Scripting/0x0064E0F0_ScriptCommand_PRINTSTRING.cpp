#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class ScriptCommand {
public:
    int PRINTSTRING(int, int);
};

// FUNCTION: 0x0064E0F0
int ScriptCommand::PRINTSTRING(int, int)
{
    ECBase::ECString s;
    int v;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    return 0;
}
