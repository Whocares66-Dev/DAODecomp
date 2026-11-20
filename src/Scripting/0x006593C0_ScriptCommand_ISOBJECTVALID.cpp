#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushInteger(int value);
};

class GameObject;
class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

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
    int pad[4];
    unsigned char type;
};

class ScriptCommand {
public:
    int ISOBJECTVALID(int, int);
};

// FUNCTION: 0x006593C0
int ScriptCommand::ISOBJECTVALID(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = 0;
    GameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        if (obj->vf18() != 0)
            value = obj->vf18() != 0;
        else if (obj->type == 4)
            value = obj->vf08() != 0;
        else if (obj->type == 3)
            value = obj->vf1C() != 0;
        else if (obj->type == 0x13)
            value = obj->vf48() != 0;
        else if (obj->type == 0x11)
            value = obj->vf4C() != 0;
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
