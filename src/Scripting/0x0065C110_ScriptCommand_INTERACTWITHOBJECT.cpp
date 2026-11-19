#include <windows.h>

class CCCreature;

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    void ForScript_InteractWithObject(int a1, int a2, int a3, int a4, int a5, unsigned char a6, bool a7);
};

class ScriptCommand {
public:
    int INTERACTWITHOBJECT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065C110
int ScriptCommand::INTERACTWITHOBJECT(int, int)
{
    unsigned int a;
    unsigned int b;
    int i1;
    int i2;
    int i3;
    int i4;
    int i5;
    CCCreature* c;

    a = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return 0xfffffd81;
    b = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return 0xfffffd81;
    i1 = 0;
    if (g_pVirtualMachine->StackPopInteger(&i1) == 0)
        return 0xfffffd81;
    i2 = 1;
    if (g_pVirtualMachine->StackPopInteger(&i2) == 0)
        return 0xfffffd81;
    i3 = 0;
    if (g_pVirtualMachine->StackPopInteger(&i3) == 0)
        return 0xfffffd81;
    i4 = 1;
    if (g_pVirtualMachine->StackPopInteger(&i4) == 0)
        return 0xfffffd81;
    i5 = 0;
    if (g_pVirtualMachine->StackPopInteger(&i5) == 0)
        return 0xfffffd81;
    c = g_clientExoApp->GetCreatureById(a);
    if (c != 0) {
        c->ForScript_InteractWithObject(b, 1, i1, i2, i3, i4 != 0, i5 != 0);
        c = g_clientExoApp->GetCreatureById(b);
        if (c != 0)
            c->ForScript_InteractWithObject(a, 0, i1, i2, i3, i4 != 0, i5 != 0);
    }
    return 0;
}
