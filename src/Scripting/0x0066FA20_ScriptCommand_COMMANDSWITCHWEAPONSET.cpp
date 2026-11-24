#include <windows.h>
#undef small
// Isolate the pool header's compact record and vector declarations.
// This call site uses the instance ABI of ReleaseCommand.
#include "CommandPool.h"

// Command's save-data view omits the integer mutator used here.
#include "Command.h"


class AIMaster {
public:
    int pad0[0x1b];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    int pad0[0x6b];
    AIMaster* aiMaster;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int COMMANDSWITCHWEAPONSET(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066FA20
int ScriptCommand::COMMANDSWITCHWEAPONSET(int, int)
{
    CommandPool* pool = (CommandPool*)this;
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    AIMaster* master = g_clientExoApp->aiMaster;
    Command* cmd = reinterpret_cast<Command*>(master->commandHandler->New());
    Command* ref = cmd;
    CDataArrays* arr = new CDataArrays();
    arr->SetInteger(0, value);
    cmd->SetType('(');
    cmd->data = arr;
    if (g_pVirtualMachine->StackPushEngineStructure(2, (int)cmd) == 0)
        return -638;
    pool->ReleaseCommand(&ref);
    return 0;
}
