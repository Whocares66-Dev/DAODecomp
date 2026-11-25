#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <vector>

class CCArea;

#include "CCModule.h"


#include "CCParty.h"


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
