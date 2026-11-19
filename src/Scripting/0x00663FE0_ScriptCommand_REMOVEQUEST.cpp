#include <windows.h>

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring();
    ~wstring();
};
}

class Journal {
public:
    bool IsInPlotGroups(void* resref);
    unsigned char RemovePlot(void* plotResRef);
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
    int REMOVEQUEST(int, int);
};

// FUNCTION: 0x00663FE0
int ScriptCommand::REMOVEQUEST(int, int)
{
    std::wstring s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    Journal* j = g_clientExoApp->GetJournal();
    if (j != 0) {
        if (!j->IsInPlotGroups(&s))
            j->RemovePlot(&s);
    }
    return 0;
}
