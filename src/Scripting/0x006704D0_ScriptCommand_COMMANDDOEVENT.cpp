#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "Command.h"
#include "CDataArrays.h"
#include "CScriptEvent.h"

// FUNCTION: 0x006704D0
int ScriptCommand::COMMANDDOEVENT(int, int)
{
    AIMaster* ai = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = ai->commandHandler;
    Command* command = 0;
    CScriptEvent* ev;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void**)&ev) == 0)
        return -639;
    if (ev != 0) {
        delete ev;
        ev = 0;
    }
    if (handler != 0) {
        command = handler->NewCommand();
        new CDataArrays();
        command->SetType(0x24);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return -638;
    reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&command);
    return 0;
}
