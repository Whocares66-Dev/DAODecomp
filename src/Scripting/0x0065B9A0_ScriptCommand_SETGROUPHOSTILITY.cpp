#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class GroupHostility {
public:
    void ForScript_SetGroupHostility(int, int, int);
};

class ClientExoApp {
public:
    char pad0[0x1b0];
    GroupHostility* groupHostility;
};

extern ClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETGROUPHOSTILITY(int, int);
};

// FUNCTION: 0x0065B9A0
int ScriptCommand::SETGROUPHOSTILITY(int, int)
{
    int a;
    int b;
    int c;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;
    GroupHostility* hostility = g_clientExoApp->groupHostility;
    if (hostility != 0)
        hostility->ForScript_SetGroupHostility(a, b, c);
    return 0;
}
