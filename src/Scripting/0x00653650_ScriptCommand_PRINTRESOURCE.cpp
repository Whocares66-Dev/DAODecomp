#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class ScriptCommand {
public:
    int PRINTRESOURCE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00653650
int ScriptCommand::PRINTRESOURCE(int, int)
{
    ECBase::ECString name;
    int value;
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    return 0;
}
