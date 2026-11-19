#include <windows.h>

class CVirtualMachine {
public:
    char pad0[0x64];
    int unk64;
    char pad1[0x288 - 0x68];
    int StackPushString(int s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETCURRENTSCRIPTNAME(int, int);
};

// FUNCTION: 0x00654D40
int ScriptCommand::GETCURRENTSCRIPTNAME(int, int)
{
    int addr = g_pVirtualMachine->unk64 * 0x240 + (int)g_pVirtualMachine + 0x288;
    int r = g_pVirtualMachine->StackPushString(addr);
    return (r != 0) ? 0 : -638;
}
