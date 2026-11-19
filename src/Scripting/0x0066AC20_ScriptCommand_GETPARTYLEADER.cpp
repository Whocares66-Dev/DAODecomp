#include <windows.h>

class SmartData {
public:
    class Attribute {
    public:
        int Get();
    };
};

class CCParty {
public:
    int pad0[0x7a];
    SmartData::Attribute leader;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETPARTYLEADER(int, int);
};

// FUNCTION: 0x0066AC20
int ScriptCommand::GETPARTYLEADER(int, int)
{
    int obj = -1;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        obj = party->leader.Get();
    int r = g_pVirtualMachine->StackPushObject(obj);
    return (r != 0) ? 0 : -638;
}
