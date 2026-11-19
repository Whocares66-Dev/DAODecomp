#include <windows.h>

class CVirtualMachine {
public:
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int RANDOMFLOAT(int, int);
};

// FUNCTION: 0x0064EB20
int ScriptCommand::RANDOMFLOAT(int, int)
{
    static unsigned s_seed;
    s_seed = s_seed * 0x343fd + 0x269ec3;
    unsigned v = (s_seed >> 0x10) & 0x7fff;
    float f = (float)((double)(int)v * 3.0518509447574615e-05);
    int r = g_pVirtualMachine->StackPushFloat(f);
    return (r != 0) ? 0 : -638;
}
