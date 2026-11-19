#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class GroupHostility {
public:
    int ForScript_IsObjectHostile(int a, int b);
};

class CClientExoApp {
public:
    char pad0[0x1b0];
    GroupHostility* groupHostility;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISHOSTILE(int, int);
};

// FUNCTION: 0x0065BA20
int ScriptCommand::ISHOSTILE(int, int)
{
    int a;
    int b;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    GroupHostility* gh = g_clientExoApp->groupHostility;
    if (gh != 0)
        value = gh->ForScript_IsObjectHostile(a, b);
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
