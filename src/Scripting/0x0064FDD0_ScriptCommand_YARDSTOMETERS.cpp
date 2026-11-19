#include <windows.h>

class CVirtualMachine {
public:
    int StackPopFloat(float* value);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int YARDSTOMETERS(int, int);
};

// FUNCTION: 0x0064FDD0
int ScriptCommand::YARDSTOMETERS(int, int)
{
    float v;
    if (g_pVirtualMachine->StackPopFloat(&v) == 0)
        return -639;
    float r = (float)((double)v * 0.9114000201225281);
    if (g_pVirtualMachine->StackPushFloat(r) != 0)
        return 0;
    return -638;
}
