#include <windows.h>

class CPlayer;

class ScriptBackend {
public:
    int ForScript_GetPlayTime();
};

class CClientExoApp {
public:
    int pad0[0x34];
    ScriptBackend* player;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETTIMEPLAYEDSECOND(int, int);
};

// FUNCTION: 0x00666B40
int ScriptCommand::GETTIMEPLAYEDSECOND(int, int)
{
    int t = -1;
    if (g_clientExoApp != 0) {
        ScriptBackend* p = g_clientExoApp->player;
        if (p != 0)
            t = p->ForScript_GetPlayTime();
    }
    int r = g_pVirtualMachine->StackPushInteger(t);
    return (r != 0) ? 0 : -638;
}
