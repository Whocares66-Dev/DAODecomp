#include "CVirtualMachine.h"
#include <windows.h>

class ScriptCommand {
public:
    int PRINTINTEGER(int, int);
};

// FUNCTION: 0x0064DF50
int ScriptCommand::PRINTINTEGER(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) != 0)
        return 0;
    return -639;
}
