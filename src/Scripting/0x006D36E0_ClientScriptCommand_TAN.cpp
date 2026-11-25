#include "CVirtualMachine.h"
#include <windows.h>
#include <math.h>

class ClientScriptCommand {
public:
    int TAN(int commandId, int nArgs);
};

// FUNCTION: 0x006D36E0
int ClientScriptCommand::TAN(int commandId, int nArgs)
{
    float v;
    if (g_VirtualMachine->StackPopFloat(&v) == 0)
        return -0x27f;
    float r = (float)tan((double)v);
    return g_VirtualMachine->StackPushFloat(r) != 0 ? 0 : -0x27e;
}
