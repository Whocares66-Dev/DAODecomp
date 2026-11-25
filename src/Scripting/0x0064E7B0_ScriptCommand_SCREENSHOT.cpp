#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class ScriptCommand {
public:
    int SCREENSHOT(int, int);
};

// FUNCTION: 0x0064E7B0
int ScriptCommand::SCREENSHOT(int, int argc)
{
    ECBase::ECString a;
    ECBase::ECString b;
    int v = 0;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    return 0;
}
