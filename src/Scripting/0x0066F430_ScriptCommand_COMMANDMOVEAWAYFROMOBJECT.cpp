#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "Command.h"
#include "CommandPool.h"
#include "CDataArrays.h"

// FUNCTION: 0x0066F430
int ScriptCommand::COMMANDMOVEAWAYFROMOBJECT(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    float dist = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&dist) == 0)
        return -639;
    int flag;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;

    AIMaster* ai = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = ai->commandHandler;
    Command* command = 0;
    if (handler != 0) {
        command = handler->NewCommand();
        CDataArrays* data = new CDataArrays();
        data->SetObject(0, obj);
        data->SetFlag(1, flag);
        data->SetFloat(0, 0.5f);
        data->SetFloat(1, 0.0f);
        data->SetFloat(4, dist);
        data->SetFlag(5, 1);
        command->SetType(0x15);
        command->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return -638;
    reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&command);
    return 0;
}
