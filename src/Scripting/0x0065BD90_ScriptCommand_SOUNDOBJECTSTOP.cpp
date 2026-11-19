#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CGameObject {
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
};

class CCSoundObject {
public:
    void Stop();
};

class ScriptCommand {
public:
    int SOUNDOBJECTSTOP(int, int);
};

// FUNCTION: 0x0065BD90
int ScriptCommand::SOUNDOBJECTSTOP(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CGameObject* o = (CGameObject*)g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        CCSoundObject* s = (CCSoundObject*)o->vf40();
        if (s != 0) {
            s->Stop();
        }
    }
    return 0;
}
