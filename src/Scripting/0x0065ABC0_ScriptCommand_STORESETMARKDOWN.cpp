#include <windows.h>

class SubObj {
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
    virtual void vf54(int v);
};

class Owner {
public:
    char pad0[0x464];
    SubObj sub;
};

class CCObject {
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
    virtual Owner* GetOwner();
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int STORESETMARKDOWN(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065ABC0
int ScriptCommand::STORESETMARKDOWN(int, int)
{
    unsigned int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int value = -1;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(objId);
    if (obj == 0)
        return 0;
    Owner* o = obj->GetOwner();
    if (o == 0)
        return 0;
    o->sub.vf54(value);
    return 0;
}
