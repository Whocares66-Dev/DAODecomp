#include "CVirtualMachine.h"
#include "ECBase/ECString.h"
#include <windows.h>

class ClientScriptCommand {
public:
    int STRINGTOINT(int id, int nArgs);
};

// FUNCTION: 0x006D2980
int ClientScriptCommand::STRINGTOINT(int id, int nArgs)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -639;
    int v = ((ECBase::ECString*)&s)->WideToLongSigned();
    if (g_VirtualMachine->StackPushInteger(v) == 0)
        return -638;
    return 0;
}
