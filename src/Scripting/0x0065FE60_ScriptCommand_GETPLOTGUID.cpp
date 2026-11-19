#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad[3];
    wstring();
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class PlotManager {
public:
    bool GetPlotGuidByResRef(std::wstring* resRef, std::wstring* guidOut);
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
    int StackPopString(std::wstring* s);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLOTGUID(int, int);
};

// FUNCTION: 0x0065FE60
int ScriptCommand::GETPLOTGUID(int, int)
{
    std::wstring resRef;
    if (g_pVirtualMachine->StackPopString(&resRef) == 0)
        return -639;
    std::wstring guid;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0) {
        if (!party->plotManager->GetPlotGuidByResRef(&resRef, &guid)) {
            guid = "";
        }
    }
    if (g_pVirtualMachine->StackPushString(&guid) == 0)
        return -638;
    return 0;
}
