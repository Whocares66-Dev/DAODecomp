#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class Notifications {
public:
    void ForScript_ShowSpecUnlockedNotification(int id);
};

class CCParty {
public:
    int pad0[0xCC];
    Notifications notifications;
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
    party->notifications.ForScript_ShowSpecUnlockedNotification(id);
    return 0;
}
