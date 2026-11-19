#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;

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
