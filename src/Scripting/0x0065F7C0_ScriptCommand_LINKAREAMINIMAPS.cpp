#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCModule {
public:
    bool ForScript_LinkAreaMiniMaps(const ECBase::ECString& a, const ECBase::ECString& b);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int LINKAREAMINIMAPS(int, int);
};

// FUNCTION: 0x0065F7C0
int ScriptCommand::LINKAREAMINIMAPS(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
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
