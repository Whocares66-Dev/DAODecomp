#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class LocString {
public:
    LocString();
    LocString& operator=(const LocString& other);
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class PlotManager {
public:
    LocString GetPlotName(std::wstring* guid);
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
    int StackPopString(std::wstring* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETPLOTNAME(int, int);
};

// FUNCTION: 0x00660390
int ScriptCommand::GETPLOTNAME(int, int)
{
    std::wstring name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    LocString result;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0 && party->plotManager != 0)
        result = party->plotManager->GetPlotName(&name);
    if (g_pVirtualMachine->StackPushInteger(result.stringId) == 0)
        return -638;
    return 0;
}
