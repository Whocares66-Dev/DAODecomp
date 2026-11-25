#include "CVirtualMachine.h"
#include <windows.h>
#include <math.h>

class ScriptCommand {
public:
    int ATAN(int, int);
};

// FUNCTION: 0x0064EE20
int ScriptCommand::ATAN(int, int)
{
    float value;
    if (g_pVirtualMachine->StackPopFloat(&value) == 0)
        return -639;
    float radians = (float)((double)value * 0.017453279346227646);
    float result = (float)atan((double)radians);
    if (g_pVirtualMachine->StackPushFloat(result) != 0)
        return 0;
    return -638;
}
