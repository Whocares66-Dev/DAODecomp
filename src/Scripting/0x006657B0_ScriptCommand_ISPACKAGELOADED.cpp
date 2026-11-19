#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ModuleResourceManager {
public:
    bool IsPackageLoaded(std::wstring* name);
};

class CClientExoApp {
public:
    char pad0[0xc0];
    ModuleResourceManager* moduleResourceManager;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISPACKAGELOADED(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006657B0
int ScriptCommand::ISPACKAGELOADED(int, int)
{
    std::wstring name;
    int loaded = 0;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    CClientExoApp* app = g_clientExoApp;
    if (app != 0) {
        ModuleResourceManager* mgr = app->moduleResourceManager;
        if (mgr != 0)
            loaded = mgr->IsPackageLoaded(&name);
    }
    if (g_pVirtualMachine->StackPushInteger(loaded) == 0)
        return -638;
    return 0;
}
