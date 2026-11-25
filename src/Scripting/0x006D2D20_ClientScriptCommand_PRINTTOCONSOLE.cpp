#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class ClientScriptCommand {
public:
    int PRINTTOCONSOLE(int id, int nArgs);
};

// FUNCTION: 0x006D2D20
int ClientScriptCommand::PRINTTOCONSOLE(int id, int nArgs)
{
    ECBase::ECString text;
    ECBase::ECString other;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return -0x27f;
    return 0;
}
