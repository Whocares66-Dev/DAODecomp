#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* id);
    int StackPopInteger(int* value);
};

class CCModule {
public:
    void SetEventEnabled(int eventId, int bEnable);
};

class Opaque {
public:
    void FUN_00681750(int, int);
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void* vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18();
    virtual void* vf1C();
    int pad0[4];
    unsigned char kind;
    void SetEventEnabled(int event, int enable);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ENABLEEVENT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00658CC0
int ScriptCommand::ENABLEEVENT(int, int)
{
    unsigned int objId;
    int enable;
    int event;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&enable) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&event) == 0)
        return -639;
    CCObject* obj = (CCObject*)g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->vf18() != 0)
        {
            CCObject* r = (CCObject*)obj->vf18();
            r->SetEventEnabled(event, enable);
            return 0;
        }
        if (obj->kind == 4)
        {
            Opaque* o = (Opaque*)obj->vf08();
            o->FUN_00681750(event, enable);
            return 0;
        }
        if (obj->kind == 3)
        {
            CCModule* m = (CCModule*)obj->vf1C();
            m->SetEventEnabled(event, enable);
        }
    }
    return 0;
}
