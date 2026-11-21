#include <windows.h>
#include "CClientVirtualMachineCommands.h"  // verified class header (tools/adopt.py)

namespace std {

}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_VirtualMachine;



class ClientScriptCommand {
public:
    int PRINTTOLOG(int commandId, int argumentCount);
};

// FUNCTION: 0x006D99F0
int ClientScriptCommand::PRINTTOLOG(int commandId, int argumentCount)
{
    std::wstring s;
    int n = 0;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&n) == 0)
        return -0x27f;
    ((CClientVirtualMachineCommands*)this)->LogScriptOutput(&s, n);
    return 0;
}
