#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "Command.h"
#include "CommandPool.h"
#include "CDataArrays.h"
#include "CScriptLocation.h"
#include "Math/Vector4f.h"
#include "Stub.h"

// FUNCTION: 0x0066F5C0
int ScriptCommand::COMMANDFLY(int, int argc)
{
    CScriptLocation* loc = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void**)&loc) == 0)
        return -639;
    int flag = 0;
    if (argc > 1) {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return -639;
    }
    AIMaster* master = g_clientExoApp->aiMaster;
    CSCommandHandler* handler = master->commandHandler;
    Command* command = handler->NewCommand();
    command->SetType(0x2a);
    command->isStatic = 1;
    CDataArrays* data = new CDataArrays();
    Math::Vector4f v1;
    v1.x = loc->position.x;
    v1.y = loc->position.y;
    v1.z = loc->position.z;
    data->SetVector(0, &v1);
    Math::Vector4f v2;
    v2.x = loc->orientation.x;
    v2.y = loc->orientation.y;
    v2.z = loc->orientation.z;
    data->SetVector(1, &v2);
    data->SetFlag(0, flag != 0);
    command->data = data;
    if (g_pVirtualMachine->StackPushEngineStructure(2, command) == 0)
        return -638;
    if (loc != 0) {
        CScriptLocation* p = loc;
        reinterpret_cast<Stub*>(p)->NoOp();
        ::operator delete(p);
        loc = 0;
    }
    reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&command);
    return 0;
}
