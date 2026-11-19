#include <windows.h>

class CEquipState {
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
    virtual void SetCanChangeEquipment(bool canChange);
};

class CClientCreature {
public:
    char pad0[0x5f4];
    CEquipState equipState;
};

class CClientExoApp {
public:
    CClientCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopObject(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCANCHANGEEQUIPMENT(int, int);
};

// FUNCTION: 0x00665C80
int ScriptCommand::SETCANCHANGEEQUIPMENT(int, int)
{
    unsigned int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CClientCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->equipState.SetCanChangeEquipment(flag != 0);
    return 0;
}
