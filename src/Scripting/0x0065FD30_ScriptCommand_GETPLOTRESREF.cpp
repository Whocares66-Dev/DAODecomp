#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

class PlotManager {
public:
    std::wstring GetPlotResRef(std::wstring* plotGuid);
};

class CCParty {
public:
    char pad0[0x210];
    PlotManager* plotManager;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLOTRESREF(int, int);
};

// FUNCTION: 0x0065FD30
int ScriptCommand::GETPLOTRESREF(int, int)
{
    std::wstring key;
    if (g_pVirtualMachine->StackPopString(&key) == 0)
        return -639;
    std::wstring result;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0) {
        result = party->plotManager->GetPlotResRef(&key);
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return -638;
    return 0;
}
