#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCModule {
public:
    int ForScript_GetObjectByTag(ECBase::ECString* tag, int id);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETOBJECTBYTAG(int id, int nArgs);
};

// FUNCTION: 0x006D3E70
int ClientScriptCommand::GETOBJECTBYTAG(int id, int nArgs)
{
    int value = -1;
    ECBase::ECString name;
    int tag;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&tag) == 0)
        return -0x27f;
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0)
        value = module->ForScript_GetObjectByTag(&name, tag);
    if (g_VirtualMachine->StackPushObject(value) == 0)
        return -0x27e;
    return 0;
}
