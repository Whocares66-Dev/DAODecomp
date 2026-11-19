#include <windows.h>

class ScriptBackend {
public:
    static int __stdcall GetCreatureProperty(float* value);
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETCREATUREATTRIBUTE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066D0A0
int ScriptCommand::GETCREATUREATTRIBUTE(int, int)
{
    float value = -1.0f;
    int status = ScriptBackend::GetCreatureProperty(&value);
    if (status == 0) {
        int v = (int)value;
        int r = g_pVirtualMachine->StackPushInteger(v);
        return (r != 0) ? 0 : -638;
    }
    return status;
}
