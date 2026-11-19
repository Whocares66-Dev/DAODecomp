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

class PartyTactics {
public:
    char pad0[0x6c];
    Stub tacticsList;
    static PartyTactics* Of(int obj);
    void SetNumTactics(unsigned n);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETNUMTACTICS(int, int);
    int SETCOMMANDFLOAT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066D600
int ScriptCommand::SETNUMTACTICS(int, int argc)
{
    int obj;
    unsigned count;
    int extra;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int*)&count) == 0)
        return -639;
    extra = 0;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&extra) == 0)
        return -639;
    PartyTactics* t = PartyTactics::Of(obj);
    if (t != 0) {
        void* v = t->tacticsList.GetAddress_0xC();
        int old;
        if (*(int*)((char*)v + 4) == 0)
            old = 0;
        else
            old = (*(int*)((char*)v + 8) - *(int*)((char*)v + 4)) >> 2;
        int diff = (int)count - old;
        t->SetNumTactics(count);
        if (diff > 0 && extra != 0) {
            CCParty* p = g_clientExoApp->GetParty();
            p->notifications.AddTacticsSlotAlert(obj, diff);
        }
    }
    return 0;
}
