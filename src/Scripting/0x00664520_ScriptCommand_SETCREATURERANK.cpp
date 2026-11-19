#include <windows.h>

class CSubObj {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetRank(int rank);
};

class CCreature {
public:
    char pad0[0x4b0];
    CSubObj sub;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(void* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCREATURERANK(int, int);
};

// FUNCTION: 0x00664520
int ScriptCommand::SETCREATURERANK(int, int)
{
    int obj = -1;
    int rank = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&rank) == 0)
        return -639;
    CCreature* c = g_clientExoApp->GetCreatureById((unsigned int)obj);
    if (c != 0)
        c->sub.SetRank(rank);
    return 0;
}
