#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <vector>

class CCArea;

class CCModule {
public:
    CCArea* CurrentArea();
};

class CCParty {
public:
    char pad0[0x234];
    std::vector<unsigned int> activePartyIds;
};

class CClientExoApp {
public:
    CCModule* GetModule();
    CCParty* GetParty();
};



extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D84E0
int ClientScriptCommand::ISCAMPAIGNLOADED(int commandId, int argumentCount)
{
    int result = 0;
    if (g_clientExoApp->GetModule() != 0) {
        if (g_clientExoApp->GetModule()->CurrentArea() != 0) {
            CCParty* party = g_clientExoApp->GetParty();
            if (!party->activePartyIds.empty())
                result = 1;
        }
    }
    int ok = g_VirtualMachine->StackPushInteger(result);
    return ok != 0 ? 0 : -0x27e;
}
