#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

class PlotManager {
public:
    std::wstring GetPlotResRef(const std::wstring& plotGuid);
};

class Journal {
public:
    void SetStoryPlot(std::wstring w0);
};

class CCParty {
public:
    char pad0[0x210];
    PlotManager* plotManager;
};

class CClientExoApp {
public:
    CCParty* GetParty();
    Journal* GetJournal();
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETSTORYPLOT(int, int);
};

// FUNCTION: 0x00663DA0
int ScriptCommand::SETSTORYPLOT(int, int)
{
    std::wstring s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        PlotManager* pm = party->plotManager;
        Journal* j = g_clientExoApp->GetJournal();
        if (j != 0 && pm != 0) {
            j->SetStoryPlot(pm->GetPlotResRef(s));
        }
    }
    return 0;
}
