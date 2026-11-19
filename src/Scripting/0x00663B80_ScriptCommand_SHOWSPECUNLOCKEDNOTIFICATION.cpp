#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptBackend {
public:
    void ForScript_ShowSpecUnlockedNotification(int id);
    int unk0;
};

class CCParty {
public:
    int pad0[0xCC];
    ScriptBackend backend;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SHOWSPECUNLOCKEDNOTIFICATION(int, int);
};

// FUNCTION: 0x00663B80
int ScriptCommand::SHOWSPECUNLOCKEDNOTIFICATION(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    party->backend.ForScript_ShowSpecUnlockedNotification(id);
    return 0;
}
