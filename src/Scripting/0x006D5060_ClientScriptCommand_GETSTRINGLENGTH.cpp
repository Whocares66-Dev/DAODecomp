#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class ClientScriptCommand {
public:
    int GETSTRINGLENGTH(int commandId, int argumentCount);
};

// FUNCTION: 0x006D5060
int ClientScriptCommand::GETSTRINGLENGTH(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPushInteger(s.size()) == 0)
        return -0x27e;
    return 0;
}
