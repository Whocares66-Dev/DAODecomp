#include "ClientScriptCommand.h"
#include <windows.h>

#include "CCModule.h"


#include "CClientExoApp.h"





// FUNCTION: 0x006D3C30
int ClientScriptCommand::SHUTDOWN(int id, int nArgs)
{
    if (g_clientExoApp->GetModule() != 0) {
        CCModule* module = g_clientExoApp->GetModule();
        if (module->CurrentArea() != 0) {
            g_clientExoApp->ReturnToStartMenu(0);
        }
    }
    return 0;
}
