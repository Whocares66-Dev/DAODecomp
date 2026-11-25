#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class ScriptCommand {
public:
    int DEBUGSENDRAWINPUTEVENT(int, int);
};

// FUNCTION: 0x00651AD0
int ScriptCommand::DEBUGSENDRAWINPUTEVENT(int, int)
{
    int v = 0;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    return 0;
}
