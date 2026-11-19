#include <windows.h>

class ScriptBackend {
public:
    static int __stdcall GetCreatureProperty(float* out);
};

class CVirtualMachine {
public:
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETCREATUREPROPERTY(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066D0E0
int ScriptCommand::GETCREATUREPROPERTY(int, int)
{
    float value = -1.0f;
    int r = ScriptBackend::GetCreatureProperty(&value);
    if (r == 0) {
        r = g_pVirtualMachine->StackPushFloat(value);
        r = (r != 0) ? 0 : -638;
    }
    return r;
}
