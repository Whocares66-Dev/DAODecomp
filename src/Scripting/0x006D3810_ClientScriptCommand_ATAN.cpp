#include <windows.h>
#include <math.h>

class CVirtualMachine {
public:
    int StackPopFloat(float* out);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int ATAN(int commandId, int nArgs);
};

// FUNCTION: 0x006D3810
int ClientScriptCommand::ATAN(int commandId, int nArgs)
{
    float a;
    float b;
    int r = g_VirtualMachine->StackPopFloat(&a);
    if (r == 0)
        return -0x27f;
    b = (float)(a * 0.017453279346227646);
    b = (float)atan((double)b);
    r = g_VirtualMachine->StackPushFloat(b);
    return r != 0 ? 0 : -0x27e;
}
