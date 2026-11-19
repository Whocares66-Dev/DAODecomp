#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class Journal {
public:
    bool IsInPlotGroups(void* resref);
    void CompletePlot(void* resref, bool fireEvent);
    void CompletePlotGroup(void* groupName, unsigned char postEvent);
};

class CClientExoApp {
public:
    Journal* GetJournal();
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CLOSEQUESTGROUP(int, int);
};

// FUNCTION: 0x00663F00
int ScriptCommand::CLOSEQUESTGROUP(int, int)
{
    std::wstring s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    Journal* j = g_clientExoApp->GetJournal();
    if (j != 0) {
        if (j->IsInPlotGroups(&s))
            j->CompletePlotGroup(&s, 0);
        else
            j->CompletePlot(&s, false);
    }
    return 0;
}
