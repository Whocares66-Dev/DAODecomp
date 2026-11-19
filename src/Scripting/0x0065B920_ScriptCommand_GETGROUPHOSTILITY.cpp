#include <windows.h>

class GroupHostility {
public:
    int ForScript_GetGroupHostility(unsigned int a, unsigned int b);
};

class CClientExoApp {
public:
    char pad0[0x1b0];
    GroupHostility* groupHostility;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETGROUPHOSTILITY(int, int);
};

// FUNCTION: 0x0065B920
int ScriptCommand::GETGROUPHOSTILITY(int, int)
{
    int value = 0;
    int b;
    int a;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    GroupHostility* gh = g_clientExoApp->groupHostility;
    if (gh != 0)
        value = gh->ForScript_GetGroupHostility(a, b);
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
