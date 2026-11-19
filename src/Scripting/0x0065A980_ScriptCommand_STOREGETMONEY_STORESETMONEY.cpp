#include <windows.h>

class Store {
public:
    char pad0[0x474];
    int money;
};

class GameObject {
public:
    virtual int vf00();
    virtual int vf04();
    virtual int vf08();
    virtual int vf0C();
    virtual int vf10();
    virtual int vf14();
    virtual int vf18();
    virtual int vf1C();
    virtual int vf20();
    virtual int vf24();
    virtual int vf28();
    virtual int vf2C();
    virtual int vf30();
    virtual int vf34();
    virtual int vf38();
    virtual int vf3C();
    virtual int vf40();
    virtual int vf44();
    virtual int vf48();
    virtual int vf4C();
    virtual Store* GetStore();
};

class CClientExoApp {
public:
    GameObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int STOREGETMONEY_STORESETMONEY(int, int);
};

// FUNCTION: 0x0065A980
int ScriptCommand::STOREGETMONEY_STORESETMONEY(int, int)
{
    unsigned int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int money = -1;
    GameObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        Store* s = o->GetStore();
        if (s != 0)
            money = s->money;
    }
    return g_pVirtualMachine->StackPushInteger(money) != 0 ? 0 : -638;
}
