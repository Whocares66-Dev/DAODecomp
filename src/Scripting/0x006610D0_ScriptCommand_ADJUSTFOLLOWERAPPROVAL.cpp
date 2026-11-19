#include <windows.h>

class Notifications {
public:
    void AddApprovalChange(int follower, int amount);
};

class CCParty {
public:
    char pad0[0x330];
    Notifications notifications;
    void ModifyFollowerApproval(int follower, int amount);
    int IsInPartyPool(unsigned int value);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ADJUSTFOLLOWERAPPROVAL(int, int argc);
    int unk0;
    int mode;
};

// FUNCTION: 0x006610D0
int ScriptCommand::ADJUSTFOLLOWERAPPROVAL(int, int argc)
{
    int optional = 0;
    unsigned int value;
    int amount;
    CCParty* party;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&amount) == 0)
        return -639;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&optional) == 0)
        return -639;
    party = g_clientExoApp->GetParty();
    if (party != 0) {
        party->ModifyFollowerApproval(value, amount);
        if (optional != 0) {
            if (g_clientExoApp->GetParty()->IsInPartyPool(value) != 0) {
                party = g_clientExoApp->GetParty();
                party->notifications.AddApprovalChange(value, amount);
            }
        }
    }
    return 0;
}
