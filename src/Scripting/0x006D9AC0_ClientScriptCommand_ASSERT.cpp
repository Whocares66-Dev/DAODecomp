#include <windows.h>
#include "CVirtualMachineScript.h"  // verified class header (tools/adopt.py)

class CVirtualMachine {
public:
    char pad0[0x64];
    int nestingLevel;
    CVirtualMachineScript scripts[1];
    int StackPopInteger(int* out);
    int StackPopString(ECBase::ECString* out);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int ASSERT(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9AC0
int ClientScriptCommand::ASSERT(int commandId, int argumentCount)
{
    ECBase::ECString message;
    int line;
    if (g_VirtualMachine->StackPopInteger(&line) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&message) == 0)
        return -0x27f;
    CVirtualMachineScript* script = &g_VirtualMachine->scripts[g_VirtualMachine->nestingLevel];
    ECBase::ECString source(script != 0 ? script->name : ECBase::ECString(L""));
    ECBase::ECString::Format(&message, L"SCRIPT ASSERT (%s.nsc):%s",
                             source.c_str(), message.c_str());
    return 0;
}
