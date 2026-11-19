#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

class CCModule {
public:
    void SetSharedCharAreaName(std::wstring name);
    void SetSharedChar2DAName(std::wstring name);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETSHAREDCHARAREANAME(int, int);
};

// FUNCTION: 0x0065F8F0
int ScriptCommand::SETSHAREDCHARAREANAME(int, int)
{
    std::wstring a;
    std::wstring b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    if (g_clientExoApp->GetModule() != 0) {
        g_clientExoApp->GetModule()->SetSharedCharAreaName(a);
        g_clientExoApp->GetModule()->SetSharedChar2DAName(b);
    }
    return 0;
}
