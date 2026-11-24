#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

// CCObject extends the verified base with the health virtual at slot 72.
class CCObject : public CGameObject {
public:
    virtual int vf074();
    virtual int vf078();
    virtual int vf07C();
    virtual int vf080();
    virtual int vf084();
    virtual int vf088();
    virtual int vf08C();
    virtual int vf090();
    virtual int vf094();
    virtual int vf098();
    virtual int vf09C();
    virtual int vf0A0();
    virtual int vf0A4();
    virtual int vf0A8();
    virtual int vf0AC();
    virtual int vf0B0();
    virtual int vf0B4();
    virtual int vf0B8();
    virtual int vf0BC();
    virtual int vf0C0();
    virtual int vf0C4();
    virtual int vf0C8();
    virtual int vf0CC();
    virtual int vf0D0();
    virtual int vf0D4();
    virtual int vf0D8();
    virtual int vf0DC();
    virtual int vf0E0();
    virtual int vf0E4();
    virtual int vf0E8();
    virtual int vf0EC();
    virtual int vf0F0();
    virtual int vf0F4();
    virtual int vf0F8();
    virtual int vf0FC();
    virtual int vf100();
    virtual int vf104();
    virtual int vf108();
    virtual int vf10C();
    virtual int vf110();
    virtual int vf114();
    virtual int vf118();
    virtual int vf11C();
    virtual int GetHealth();
};

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETHEALTH(int, int);
};

// FUNCTION: 0x0065A1E0
int ScriptCommand::GETHEALTH(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int health = -1;
    CGameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        health = static_cast<CCObject*>(obj)->GetHealth();
    return g_pVirtualMachine->StackPushInteger(health) != 0 ? 0 : -638;
}
