#include <windows.h>

int _ftol2_sse();

class CVirtualMachine {
public:
    int StackPopFloat(float* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int FLOATTOINT(int, int);
};

// FUNCTION: 0x0064F3F0
int ScriptCommand::FLOATTOINT(int, int)
{
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    int v = (int)f;
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}
