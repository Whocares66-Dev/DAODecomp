#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class PlotManager {
public:
    void SetPlotFlag(std::wstring* guid, int flag, bool value, bool callScript, unsigned int owner);
};

class CCParty {
public:
    char pad0[0x210];
    PlotManager* plotManager;
};

class CCCreature {
public:
    CCParty* GetParty();
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopString(std::wstring* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETPARTYPLOTFLAG(int, int);
    int unk0;
    int mode;
    unsigned int owner;
};

// FUNCTION: 0x0065FB90
int ScriptCommand::SETPARTYPLOTFLAG(int argc, int argc2)
{
    int flag = 0;
    int value = 0;
    int callScript = 0;
    std::wstring name;
    unsigned int guid;
    if (g_pVirtualMachine->StackPopObject(&guid) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (argc == 0x295) {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return -639;
    }
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (argc == 0x295 && argc2 >= 5) {
        if (g_pVirtualMachine->StackPopInteger(&callScript) == 0)
            return -639;
    }
    CCParty* party = g_clientExoApp->GetParty();
    if (party == 0) {
        CCCreature* creature = g_clientExoApp->GetCreatureById(guid);
        if (creature != 0)
            party = creature->GetParty();
    }
    if (party != 0 && party->plotManager != 0 && argc == 0x295)
        party->plotManager->SetPlotFlag(&name, flag, value != 0, callScript != 0, owner);
    return 0;
}
