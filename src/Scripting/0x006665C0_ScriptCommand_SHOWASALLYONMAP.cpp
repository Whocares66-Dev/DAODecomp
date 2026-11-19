#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CSubObj {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21(bool flag);
};

class CClientCreature {
public:
    int pad0[0x32d];
    CSubObj unkCB4;
};

class CClientExoApp {
public:
    CClientCreature* GetCreatureById(int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SHOWASALLYONMAP(int, int);
};

// FUNCTION: 0x006665C0
int ScriptCommand::SHOWASALLYONMAP(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CClientCreature* c = g_clientExoApp->GetCreatureById(id);
    int flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    if (c != 0)
        c->unkCB4.vf21(flag != 0);
    return 0;
}
