#include <windows.h>
#pragma push_macro("small")
#undef small
// Supply the matched CDataArrays setters missing from this header.
#define GetInteger(index) GetInteger(index); \
    void SetObject(unsigned int index_, unsigned int value); \
    void SetFlag(unsigned int index_, int value); \
    void SetFloat(unsigned int index_, float value)
#include "Command.h"
#undef GetInteger
#pragma pop_macro("small")

// Restore the full Command type before the declaration of CommandPool::New.
#pragma push_macro("Command")
#define Command CommandPoolHeaderCommand
#define SetSequence __pragma(pop_macro("Command")) SetSequence
#define vector CommandPoolHeaderVector
#include <CommandPool.h>
#undef vector
#undef SetSequence

class ClientAIMaster {
public:
    int pad0[0x6c / 4];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    int pad0[0x1ac / 4];
    ClientAIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopInteger(int* out);
    int StackPopFloat(float* out);
    int StackPushEngineStructure(int type, Command* command);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int COMMANDMOVETOOBJECT(int commandId, int argumentCount);
};

struct MoveCommand { Command* value; };
__forceinline MoveCommand EmptyMoveCommand() { return MoveCommand(); }

// FUNCTION: 0x006DA300
int ClientScriptCommand::COMMANDMOVETOOBJECT(int commandId, int argumentCount)
{
    MoveCommand current = EmptyMoveCommand();
    Command* held = current.value;
    int targetId;
    int flag1;
    int flag5;
    float distance;
    if (g_VirtualMachine->StackPopObject(&targetId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&flag1) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopFloat(&distance) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&flag5) == 0)
        return -0x27f;

    ClientAIMaster* ai = g_clientExoApp->aiMaster;
    CommandPool* handler = ai->commandHandler;
    if (handler != 0) {
        current.value = handler->New();
        held = current.value;
        CDataArrays* data = new CDataArrays;
        data->SetObject(0, targetId);
        data->SetFlag(1, flag1);
        data->SetFloat(0, distance);
        data->SetFloat(1, distance);
        data->SetFlag(5, flag5);
        current.value->SetType(0x15);
        current.value->data = data;
    }
    if (g_VirtualMachine->StackPushEngineStructure(2, current.value) == 0)
        return -0x27e;
    // This call site passes the script implementer in ECX to the shared release routine.
    typedef void (__thiscall *ReleaseCommandFn)(ClientScriptCommand*, void*);
    reinterpret_cast<ReleaseCommandFn>(&CommandPool::ReleaseCommand)(this, &held);
    return 0;
}
