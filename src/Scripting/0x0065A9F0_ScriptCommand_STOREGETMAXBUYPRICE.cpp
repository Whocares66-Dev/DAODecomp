#include <windows.h>

class CObjectInfo {
public:
    char pad0[0x478];
    int field478;
};

class CGameObject {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual CObjectInfo* GetInfo();
};

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int STOREGETMAXBUYPRICE(int, int);
};

// FUNCTION: 0x0065A9F0
int ScriptCommand::STOREGETMAXBUYPRICE(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = -1;
    CGameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        CObjectInfo* info = obj->GetInfo();
        if (info != 0)
            value = info->field478;
    }
    return (g_pVirtualMachine->StackPushInteger(value) != 0) ? 0 : -638;
}
