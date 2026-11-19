#include <windows.h>

class CClientExoApp {
public:
    DWORD GetControlledCreatureId();
};

class CVirtualMachine {
public:
    int StackPushObject(int value);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETPCSPEAKER(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00661870
int ScriptCommand::GETPCSPEAKER(int, int)
{
    DWORD id = 0xffffffff;
    if (mode == 1)
        id = g_clientExoApp->GetControlledCreatureId();
    int r = g_pVirtualMachine->StackPushObject((int)id);
    return (r != 0) ? 0 : -638;
}
