#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class Notifications {
public:
    void ForScript_ShowAreaUnlockedNotification(ECBase::ECString* a, ECBase::ECString* b);
};

class CCParty {
public:
    char pad0[0x330];
    Notifications notifications;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SHOWAREAUNLOCKEDNOTIFICATION(int, int);
};

// FUNCTION: 0x00663BD0
int ScriptCommand::SHOWAREAUNLOCKEDNOTIFICATION(int, int argc)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (argc > 1) {
        if (g_pVirtualMachine->StackPopString(&b) == 0)
            return -639;
    }
    CCParty* party = g_clientExoApp->GetParty();
    party->notifications.ForScript_ShowAreaUnlockedNotification(&a, &b);
    return 0;
}
