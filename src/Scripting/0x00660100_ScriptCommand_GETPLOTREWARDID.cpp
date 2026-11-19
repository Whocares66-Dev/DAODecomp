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
    int GetFlagRewardId(std::wstring* guid, int flag);
};

class CCParty {
public:
    int pad0[0x84];
    PlotManager* plotManager;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETPLOTREWARDID(int, int);
};

// FUNCTION: 0x00660100
int ScriptCommand::GETPLOTREWARDID(int, int)
{
    std::wstring s;
    int v;
    int value = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
        value = party->plotManager->GetFlagRewardId(&s, v);
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}
