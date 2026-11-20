#include <windows.h>

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class WorldTimer;

namespace EC { class WorldTimer; }
class CClientExoApp {
public:
    int pad0[0x35];
    EC::WorldTimer* worldTimer;
};

extern CClientExoApp* g_clientExoApp;

DWORD FUN_0041E870();

class ClientScriptCommand {
public:
    int GETTIME(int commandId, int argumentCount);
};

// FUNCTION: 0x006D5CB0
int ClientScriptCommand::GETTIME(int commandId, int argumentCount)
{
    DWORD t = 0;
    if (g_clientExoApp != 0 && g_clientExoApp->worldTimer != 0)
        t = FUN_0041E870();
    int r = g_VirtualMachine->StackPushInteger((int)t);
    return r != 0 ? 0 : -0x27e;
}
