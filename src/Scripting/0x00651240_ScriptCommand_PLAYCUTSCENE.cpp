#include "CVirtualMachine.h"
#include <windows.h>

class ScriptCommand {
public:
    int PLAYCUTSCENE(int, int);
};

// FUNCTION: 0x00651240
int ScriptCommand::PLAYCUTSCENE(int, int)
{
    int obj = -1;
    int r = g_pVirtualMachine->StackPopObject(&obj);
    return (r != 0) ? 0 : -639;
}
