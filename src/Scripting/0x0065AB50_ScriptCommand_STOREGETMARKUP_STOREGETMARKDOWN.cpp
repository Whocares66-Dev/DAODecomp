#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPushInteger(int value);
};

class Store {
public:
    char pad0[0x478];
    int maxBuyPrice;
};

class GameObject {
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
    virtual Store* GetStore();
};

class CClientExoApp {
public:
    GameObject* GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int STOREGETMARKUP_STOREGETMARKDOWN(int, int);
};

// FUNCTION: 0x0065AB50
int ScriptCommand::STOREGETMARKUP_STOREGETMARKDOWN(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = 100;
    GameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        Store* s = obj->GetStore();
        if (s != 0)
            value = s->maxBuyPrice;
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
