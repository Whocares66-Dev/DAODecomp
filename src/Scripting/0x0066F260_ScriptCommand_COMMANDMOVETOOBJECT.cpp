#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "Command.h"
#include "CommandPool.h"
#include "CDataArrays.h"

// FUNCTION: 0x0066F260
int ScriptCommand::COMMANDMOVETOOBJECT(int, int)
{
    Command* command = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int flag1;
    if (g_pVirtualMachine->StackPopInteger(&flag1) == 0)
        return -639;
    float minDist;
    if (g_pVirtualMachine->StackPopFloat(&minDist) == 0)
        return -639;
    int flag5;
    if (g_pVirtualMachine->StackPopInteger(&flag5) == 0)
        return -639;
    float maxDist = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&maxDist) == 0)
        return -639;
    if (maxDist < minDist)
        maxDist = minDist;

    AIMaster* ai = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = ai->commandHandler;
    if (handler != 0) {
        command = handler->NewCommand();
        CDataArrays* data = new CDataArrays();
        data->SetObject(0, obj);
        data->SetFlag(1, flag1);
        data->SetFloat(0, maxDist);
        data->SetFloat(1, minDist);
        data->SetFlag(5, flag5);
        command->SetType(0x15);
        command->data = data;
    }

    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return -638;
    reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&command);
    return 0;
}
