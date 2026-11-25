#include "CVirtualMachine.h"
#include <windows.h>

class ScriptCommand {
public:
    int PRINTTOLOGANDFLUSH(int, int);
};

// FUNCTION: 0x0064E250
int ScriptCommand::PRINTTOLOGANDFLUSH(int, int)
{
    void* s;
    if (g_pVirtualMachine->StackPeekString(&s, 0) == 0)
        return -639;
    g_pVirtualMachine->StackPopCells(1);
    return 0;
}
