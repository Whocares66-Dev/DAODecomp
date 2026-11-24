#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

class CScriptEvent;
class CGameEffect;
class CRes;

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CScriptEvent {
public:
    char pad0[0x20];
    int type;
    unsigned int GetIntegerAt(unsigned int index);
};

class CGameEffect {
public:
    void SetInvalidWord(int param_1);
};

class CRes {
public:
    char pad0[0x2a8];
    CScriptEvent* ev2a8;
    char pad2ac[0x390 - 0x2ac];
    CScriptEvent* ev390;
    char pad394[0x3c4 - 0x394];
    CScriptEvent* ev3c4;
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETISCURRENTEFFECTVALID(int, int);
    int unk0;
    int mode;
    int unk8;
};

// FUNCTION: 0x00660580
int ScriptCommand::SETISCURRENTEFFECTVALID(int, int)
{
    int flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(unk8);
    if (obj == 0)
        return 0;
    CScriptEvent* ev;
    if (obj->vf18() != 0) {
        CRes* r = (CRes*)obj->vf18();
        if (r == 0)
            return 0;
        ev = r->ev2a8;
    } else {
        if (obj->objectType == 4) {
            CRes* r = (CRes*)obj->vf08();
            if (r == 0)
                return 0;
            ev = r->ev3c4;
        } else {
            if (obj->objectType != 3)
                return 0;
            CRes* r = (CRes*)obj->vf1C();
            if (r == 0)
                return 0;
            ev = r->ev390;
        }
    }
    if (ev != 0 && (ev->type == 0x21 || ev->type == 0x22)) {
        CGameEffect* e = (CGameEffect*)ev->GetIntegerAt(0);
        if (e != 0)
            e->SetInvalidWord(flag == 0);
    }
    return 0;
}
