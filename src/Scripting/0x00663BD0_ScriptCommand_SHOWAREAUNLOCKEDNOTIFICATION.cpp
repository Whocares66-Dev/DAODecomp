#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring(const wchar_t* s);
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class Notifications {
public:
    void ForScript_ShowAreaUnlockedNotification(std::wstring* a, std::wstring* b);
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
    std::wstring a;
    std::wstring b;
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
