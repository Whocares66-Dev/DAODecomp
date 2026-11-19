#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int DEBUGSETCURSORPOSITION(int, int);
};

// FUNCTION: 0x00651B90
int ScriptCommand::DEBUGSETCURSORPOSITION(int, int)
{
    int a = 0;
    int b = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) != 0)
        return 0;
    return -639;
}
