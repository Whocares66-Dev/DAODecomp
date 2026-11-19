#include <windows.h>

class CGameObject {
public:
    virtual int vf000() { return 0; }
    virtual int vf004() { return 0; }
    virtual int vf008() { return 0; }
    virtual int vf00C() { return 0; }
    virtual int vf010() { return 0; }
    virtual int vf014() { return 0; }
    virtual int vf018() { return 0; }
    virtual int vf01C() { return 0; }
    virtual int vf020() { return 0; }
    virtual int vf024() { return 0; }
    virtual int vf028() { return 0; }
    virtual int vf02C() { return 0; }
    virtual int vf030() { return 0; }
    virtual int vf034() { return 0; }
    virtual int vf038() { return 0; }
    virtual int vf03C() { return 0; }
    virtual int vf040() { return 0; }
    virtual int vf044() { return 0; }
    virtual int vf048() { return 0; }
    virtual int vf04C() { return 0; }
    virtual int vf050() { return 0; }
    virtual int vf054() { return 0; }
    virtual int vf058() { return 0; }
    virtual int vf05C() { return 0; }
    virtual int vf060() { return 0; }
    virtual int vf064() { return 0; }
    virtual int vf068() { return 0; }
    virtual int vf06C() { return 0; }
    virtual int vf070() { return 0; }
    virtual int vf074() { return 0; }
    virtual int vf078() { return 0; }
    virtual int vf07C() { return 0; }
    virtual int vf080() { return 0; }
    virtual int vf084() { return 0; }
    virtual int vf088() { return 0; }
    virtual int vf08C() { return 0; }
    virtual int vf090() { return 0; }
    virtual int vf094() { return 0; }
    virtual int vf098() { return 0; }
    virtual int vf09C() { return 0; }
    virtual int vf0A0() { return 0; }
    virtual int vf0A4() { return 0; }
    virtual int vf0A8() { return 0; }
    virtual int vf0AC() { return 0; }
    virtual int vf0B0() { return 0; }
    virtual int vf0B4() { return 0; }
    virtual int vf0B8() { return 0; }
    virtual int vf0BC() { return 0; }
    virtual int vf0C0() { return 0; }
    virtual int vf0C4() { return 0; }
    virtual int vf0C8() { return 0; }
    virtual int vf0CC() { return 0; }
    virtual int vf0D0() { return 0; }
    virtual int vf0D4() { return 0; }
    virtual int vf0D8() { return 0; }
    virtual int vf0DC() { return 0; }
    virtual int vf0E0() { return 0; }
    virtual int vf0E4() { return 0; }
    virtual int vf0E8() { return 0; }
    virtual int vf0EC() { return 0; }
    virtual int vf0F0() { return 0; }
    virtual int vf0F4() { return 0; }
    virtual int vf0F8() { return 0; }
    virtual int vf0FC() { return 0; }
    virtual int vf100() { return 0; }
    virtual int vf104() { return 0; }
    virtual int vf108() { return 0; }
    virtual int vf10C() { return 0; }
    virtual int vf110() { return 0; }
    virtual int vf114() { return 0; }
    virtual int vf118() { return 0; }
    virtual int vf11C() { return 0; }
    virtual int vf120() { return 0; }
};

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETHEALTH(int, int);
};

// FUNCTION: 0x0065A1E0
int ScriptCommand::GETHEALTH(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int health = -1;
    CGameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        health = obj->vf120();
    return g_pVirtualMachine->StackPushInteger(health) != 0 ? 0 : -638;
}
