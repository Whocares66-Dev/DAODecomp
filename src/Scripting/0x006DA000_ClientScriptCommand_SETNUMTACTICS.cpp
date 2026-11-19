#include <windows.h>

class Stub {
public:
    void* GetAddress_0xC();
};

class Notifications {
public:
    void AddTacticsSlotAlert(int follower, int numTactics);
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

class PartyTactics {
public:
    char pad0[0x6c];
    Stub tacticsList;
    static PartyTactics* Of(void* obj);
    void SetNumTactics(int n);
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int SETNUMTACTICS(int commandId, int argumentCount);
};

// FUNCTION: 0x006DA000
int ClientScriptCommand::SETNUMTACTICS(int commandId, int argumentCount)
{
    void* obj;
    int count;
    int flag;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&count) == 0)
        return -0x27f;
    flag = 0;
    if (argumentCount > 2) {
        if (g_VirtualMachine->StackPopInteger(&flag) == 0)
            return -0x27f;
    }
    PartyTactics* tactics = PartyTactics::Of(obj);
    if (tactics != 0) {
        int* list = (int*)tactics->tacticsList.GetAddress_0xC();
        int oldCount;
        if (list[1] == 0)
            oldCount = 0;
        else
            oldCount = (list[2] - list[1]) >> 2;
        int diff = count - oldCount;
        tactics->SetNumTactics(count);
        if (diff > 0 && flag != 0) {
            CCParty* party = g_clientExoApp->GetParty();
            party->notifications.AddTacticsSlotAlert((int)obj, diff);
        }
    }
    return 0;
}
