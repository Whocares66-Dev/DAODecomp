#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class ScriptCommand {
public:
    int IGNORESTRING(int, int);
};

// FUNCTION: 0x0064E450
int ScriptCommand::IGNORESTRING(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    return 0;
}
