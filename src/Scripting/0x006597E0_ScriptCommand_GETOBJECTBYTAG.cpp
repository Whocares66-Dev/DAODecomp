#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    ~wstring();
};
}

class CCModule {
public:
    int ForScript_GetObjectByTag(std::wstring* tag, int id);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETOBJECTBYTAG(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006597E0
int ScriptCommand::GETOBJECTBYTAG(int, int)
{
    int value = -1;
    std::wstring tag;
    int id;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0)
        value = m->ForScript_GetObjectByTag(&tag, id);
    if (g_pVirtualMachine->StackPushObject(value) == 0)
        return -638;
    return 0;
}
