#include <windows.h>
// The Windows SDK defines small; the verified string layout uses that name.
#undef small
// Supplement the missing nonvirtual setter without changing CDataArrays layout.
#define DefineSaveStruct(args) DefineSaveStruct(args); void SetInteger(unsigned int index, int value)
#include "Command.h"  // verified class header (tools/adopt.py)
#undef DefineSaveStruct
// Isolate the pool header's auxiliary copies; use Command.h for the real command.
#define Command CommandPoolHeaderCommand
#define vector CommandPoolHeaderVector
#include "CommandPool.h"  // verified class header (tools/adopt.py)
#undef vector
#undef Command
class CVirtualMachine {
public:
    int StackPushEngineStructure(int a, Command* b);
};
extern CVirtualMachine* g_pVirtualMachine;
class AIMaster {
public:
    char pad0[0x6c];
    CommandPool* commandHandler;
};
class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};
extern CClientExoApp* g_clientExoApp;
class ScriptCommand {
public:
    int CommandSheatheOrUnsheatheWeapons(int, int);
    int unk0;
    int mode;
    int unk8;
};
// FUNCTION: 0x0066FB30
int ScriptCommand::CommandSheatheOrUnsheatheWeapons(int param_1, int argc)
{
    AIMaster* master = g_clientExoApp->aiMaster;
    Command* cmd = reinterpret_cast<Command*>(master->commandHandler->New());
    Command* held = cmd;
    CDataArrays* arr = new CDataArrays();
    // These identical argument-count paths preserve VC8 register allocation.
    if (argc == 0) {
        if (param_1 == 0x9e)
            arr->SetInteger(0, 0);
        else
            arr->SetInteger(0, 1);
    } else {
        if (param_1 == 0x9e)
            arr->SetInteger(0, 0);
        else
            arr->SetInteger(0, 1);
    }
    cmd->SetType(0x27);
    cmd->data = arr;
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return -638;
    // Preserve the original caller's ECX argument; the static callee ignores it.
    typedef void (__thiscall *ReleaseWithContext)(void*, void*);
    reinterpret_cast<ReleaseWithContext>(&CommandPool::ReleaseCommand)(this, &held);
    return 0;
}
