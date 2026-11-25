#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class ScriptCommand {
public:
    int PRINTTOSCREEN(int, int);
};

// FUNCTION: 0x0064E290
int ScriptCommand::PRINTTOSCREEN(int, int)
{
    ECBase::ECString s;
    float f = 15.0f;
    int n = 12;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    return 0;
}
