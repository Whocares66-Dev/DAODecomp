#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "Command.h"
#include "CommandPool.h"
#include "CDataArrays.h"

// FUNCTION: 0x0066F770
int ScriptCommand::COMMANDUSEOBJECT(int, int)
{
    int objectId;
    int useOption;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&useOption) == 0)
        return -639;

    AIMaster* ai = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = ai->commandHandler;
    CDataArrays* data = 0;
    Command* command = 0;
    if (handler != 0) {
        command = handler->NewCommand();
        data = new CDataArrays();
        data->SetObject(0, objectId);
        data->SetInteger(0, useOption);
        command->SetType(0x1f);
        command->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return -638;
    reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&command);
    return 0;
}
