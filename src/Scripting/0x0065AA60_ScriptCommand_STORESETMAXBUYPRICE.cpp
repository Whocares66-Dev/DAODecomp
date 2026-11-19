#include <windows.h>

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
    virtual int vf50();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

class CClientExoApp {
public:
    GameObject* GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int STORESETMAXBUYPRICE(int, int);
};

// FUNCTION: 0x0065AA60
int ScriptCommand::STORESETMAXBUYPRICE(int, int)
{
    int value;
    unsigned int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    value = -1;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    GameObject* obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0) {
        GameObject* p = (GameObject*)obj->vf50();
        if (p != 0) {
            *(int*)((char*)p + 0x478) = value;
        }
    }
    return 0;
}
