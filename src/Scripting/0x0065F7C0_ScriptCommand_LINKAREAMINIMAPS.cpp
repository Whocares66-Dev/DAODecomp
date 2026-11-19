#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CCModule {
public:
    bool ForScript_LinkAreaMiniMaps(const std::wstring& a, const std::wstring& b);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int LINKAREAMINIMAPS(int, int);
};

// FUNCTION: 0x0065F7C0
int ScriptCommand::LINKAREAMINIMAPS(int, int)
{
    std::wstring a;
    std::wstring b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    bool r = g_clientExoApp->GetModule()->ForScript_LinkAreaMiniMaps(a, b);
    int v = r;
    if (g_pVirtualMachine->StackPushInteger(v) == 0)
        return -638;
    return 0;
}
