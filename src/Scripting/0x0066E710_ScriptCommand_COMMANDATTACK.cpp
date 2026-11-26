#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "Command.h"
#include "CommandPool.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CSCommandHandler.h"

// FUNCTION: 0x0066E710
int ScriptCommand::COMMANDATTACK(int, int argc)
{
    int ival;
    Command* made = 0;
    Command* cmd = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    ival = 0;
    if (argc > 1) {
        if (g_pVirtualMachine->StackPopInteger(&ival) == 0)
            return -639;
    }
    AIMaster* ai = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = ai->commandHandler;
    if (handler != 0) {
        made = handler->NewCommand();
        cmd = made;
        if (made != 0) {
            CDataArrays* arr = new CDataArrays();
            arr->SetObject(0, obj);
            arr->SetInteger(2, ival);
            made->SetType(1);
            made->data = arr;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, made) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand(&cmd);
    return 0;
}
