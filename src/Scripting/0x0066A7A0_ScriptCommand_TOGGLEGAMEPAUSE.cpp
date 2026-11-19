#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class Stub {
public:
    char GetByte_0xC();
};

class CClientExoApp {
public:
    char pad0[0xd8];
    int unkD8;
    void SetPaused(bool paused, int unused);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int TOGGLEGAMEPAUSE(int, int);
};

// FUNCTION: 0x0066A7A0
int ScriptCommand::TOGGLEGAMEPAUSE(int, int)
{
    int flag;
    int r = g_pVirtualMachine->StackPopInteger(&flag);
    if (r == 0) {
        CClientExoApp* app = g_clientExoApp;
        app->SetPaused(((Stub*)&app->unkD8)->GetByte_0xC() == 0, r);
        return 0;
    }
    if (flag != 0) {
        g_clientExoApp->SetPaused(true, 0);
        return 0;
    }
    g_clientExoApp->SetPaused(false, 0);
    return 0;
}
