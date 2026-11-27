#include "CClientExoApp.h"
#include "CVirtualMachineCommands.h"
#include "CScriptEvent.h"
// Candidate for 0x00652D60 CVirtualMachineCommands::CreateGameDefinedStructure.

#include "CommandPool.h"  // verified class header (tools/adopt.py)
#include "CScriptLocation.h"  // verified class header (tools/adopt.py)


#include "CGameEffect.h"

struct AiMaster {
    char pad0[0x6c];
    CommandPool* commandHandler;
};


extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x00652D60
void* CVirtualMachineCommands::CreateGameDefinedStructure(int type)
{
    if (type == 0) {
        return new CScriptEvent();
    }
    if (type == 1) {
        return new CScriptLocation();
    }
    if (type == 2) {
        void* result = 0;
        CClientExoApp* app = g_clientExoApp;
        AiMaster* ai = (AiMaster *)(app->aiMaster);
        CommandPool* h = ai->commandHandler;
        if (h != 0) {
            result = h->New();
        }
        return result;
    }
    if (type == 3) {
        return new CGameEffect(0);
    }
    if (type == 4) {
        return new CGameEffect(0);
    }
    return 0;
}
