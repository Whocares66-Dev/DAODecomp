#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    void UnregisterEventListener(unsigned int listenerId, int eventType);
};

class CCArea {
public:
    void UnregisterEventListener(unsigned int listener_id, int event_id);
};

class CCModule {
public:
    void UnregisterEventListener(void* listener, int eventId);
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
    int unk04[4];
    unsigned char objectType;
};

class ScriptCommand {
public:
    int UNREGISTEREVENTLISTENER(int, int);
};

// FUNCTION: 0x00658F20
int ScriptCommand::UNREGISTEREVENTLISTENER(int, int)
{
    int a;
    int b;
    int c;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(a);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            CCObject* o = (CCObject*)obj->vf18();
            o->UnregisterEventListener(b, c);
            return 0;
        }
        if (obj->objectType == 4) {
            CCArea* ar = (CCArea*)obj->vf08();
            ar->UnregisterEventListener(b, c);
            return 0;
        }
        if (obj->objectType == 3) {
            CCModule* m = (CCModule*)obj->vf1C();
            m->UnregisterEventListener((void*)b, c);
        }
    }
    return 0;
}
