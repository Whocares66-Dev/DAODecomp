#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <stdlib.h>



// FUNCTION: 0x006D3130
int ClientScriptCommand::RANDOM(int id, int nArgs)
{
    int range;
    int result = 0;
    if (g_VirtualMachine->StackPopInteger(&range) == 0)
        return -0x27f;
    if (range != 0) {
        result = rand() % range;
        if (range < 0)
            result = -result;
    }
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : -0x27e;
}
