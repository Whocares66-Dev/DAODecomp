// Isolate auxiliary declarations shared by the standalone verified headers.
#define CDataArrays CommandHeaderDataArrays
#include "Command.h"  // verified class header (tools/adopt.py)
#undef CDataArrays
#define Command CommandPoolHeaderCommand
#define vector CommandPoolHeaderVector
#include "CommandPool.h"  // verified class header (tools/adopt.py)
#undef vector
#undef Command

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void SetInteger(unsigned int index, int value);
    void SetFlag(unsigned int index, int value);
};

class CAIMaster {
public:
    char pad0[0x6c];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    CAIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int type, Command* command);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int COMMANDPLAYANIMATION(int, int);
    int unk0;
    int mode;
};

struct AnimationCommand { Command* value; };
__forceinline AnimationCommand EmptyCommand() { return AnimationCommand(); }

// FUNCTION: 0x0066FC20
int ScriptCommand::COMMANDPLAYANIMATION(int, int argc)
{
    int useDefault;
    int animation = 0;
    CAIMaster* master = g_clientExoApp->aiMaster;
    CommandPool* handler = master->commandHandler;
    Command* holder;
    AnimationCommand command = EmptyCommand();
    holder = command.value;
    if (g_pVirtualMachine->StackPopInteger(&animation) == 0)
        return -639;
    int animationOption = 0;
    if (argc > 1) {
        if (g_pVirtualMachine->StackPopInteger(&animationOption) == 0)
            return -639;
    }
    int animationFlag = 0;
    if (argc > 2) {
        CVirtualMachine* vm = g_pVirtualMachine;
        if (vm->StackPopInteger(&animationFlag) == 0)
            return -639;
    }
    useDefault = 1;
    if (argc > 3) {
        if (g_pVirtualMachine->StackPopInteger(&useDefault) == 0)
            return -639;
    }
    if (handler != 0) {
        command.value = reinterpret_cast<Command*>(handler->New());
        holder = command.value;
        CDataArrays* data = new CDataArrays();
        int flag = 0;
        if (useDefault == 0)
            flag = 2;
        data->SetInteger(0, animation);
        data->SetInteger(2, animationOption);
        data->SetInteger(7, flag);
        data->SetFlag(4, animationFlag);
        command.value->SetType(0x0e);
        command.value->data = reinterpret_cast<CommandHeaderDataArrays*>(data);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, command.value) == 0)
        return -638;
    // This caller uses the member-call ABI of the folded release routine.
    typedef void (__thiscall *ReleaseCommandCall)(CommandPool*, void*);
    reinterpret_cast<ReleaseCommandCall>(&CommandPool::ReleaseCommand)(
        reinterpret_cast<CommandPool*>(this), &holder);
    return 0;
}

