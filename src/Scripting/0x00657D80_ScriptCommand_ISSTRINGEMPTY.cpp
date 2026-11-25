#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class ScriptCommand {
public:
    int ISSTRINGEMPTY(int, int);
};

// FUNCTION: 0x00657D80
int ScriptCommand::ISSTRINGEMPTY(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    CVirtualMachine* vm = g_pVirtualMachine;
    int empty = (s.size() == 0);
    if (vm->StackPushInteger(empty) == 0)
        return -638;
    return 0;
}
