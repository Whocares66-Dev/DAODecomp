#include <windows.h>
#include <math.h>

class CVirtualMachine {
public:
    int StackPopFloat(float* out);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int COS(int, int);
};

// FUNCTION: 0x0064EC30
int ScriptCommand::COS(int, int)
{
    float v;
    int r = g_pVirtualMachine->StackPopFloat(&v);
    if (r == 0)
        return -0x27f;
    float c = (float)cos((double)v);
    r = g_pVirtualMachine->StackPushFloat(c);
    return r != 0 ? 0 : -0x27e;
}
