#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

class CGameObject {
public:
    virtual void* vf00();
    virtual void* vf04();
    virtual void* vf08();
    virtual void* vf0C();
    virtual void* vf10();
    virtual void* vf14();
    virtual void* vf18();
    virtual void* vf1C();
    virtual void* vf20();
    virtual void* vf24();
    char pad4[0x10];
    unsigned char objType;
};

class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

struct AppearInfo {
    char pad[0x58];
    unsigned short appearance;
};

struct ActorX {
    char pad[0x7b0];
    AppearInfo* info;
};

struct ObjY {
    char pad[0x4f0];
    unsigned short v;
};

class ScriptCommand {
public:
    int GETAPPEARANCETYPE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065D6D0
int ScriptCommand::GETAPPEARANCETYPE(int, int)
{
    int obj;
    unsigned int value = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CGameObject* p = g_clientExoApp->GetGameObjectById(obj);
    if (p != 0) {
        unsigned int t = p->objType;
        if (t != 6) {
            if (t == 0xa) {
                ObjY* y = (ObjY*)p->vf24();
                if (y != 0)
                    value = y->v;
            }
        } else {
            ActorX* a = (ActorX*)p->vf10();
            if (a != 0 && a->info != 0)
                value = a->info->appearance;
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}
