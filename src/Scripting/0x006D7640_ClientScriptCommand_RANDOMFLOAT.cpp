#include <windows.h>

class CVirtualMachine {
public:
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int RANDOMFLOAT(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7640
int ClientScriptCommand::RANDOMFLOAT(int commandId, int argumentCount)
{
    static unsigned int s_randomSeed;
    s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
    int r = (int)((s_randomSeed >> 0x10) & 0x7fff);
    float f = (float)((double)r * 3.0518509447574615e-05);
    int ok = g_VirtualMachine->StackPushFloat(f);
    return ok != 0 ? 0 : -0x27e;
}
