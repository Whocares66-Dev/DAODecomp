#include "CVirtualMachine.h"
#include <windows.h>

class ScriptCommand {
public:
    int FEETTOMETERS(int, int);
};

// FUNCTION: 0x0064FD70
int ScriptCommand::FEETTOMETERS(int, int)
{
    float feet;
    if (g_pVirtualMachine->StackPopFloat(&feet) == 0)
        return -639;
    float meters = feet * 0.30480000376701355;
    return g_pVirtualMachine->StackPushFloat(meters) != 0 ? 0 : -638;
}
