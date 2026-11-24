#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

class CAppearance {
public:
    char pad0[0x1f0];
    CAppearance();
    void CopyFrom(const void* src);
    void SetGender(unsigned char g);
};

class CCCreature {
public:
    char pad0[0x7b0];
    CAppearance* appearance;
    unsigned char GetGender();
    void SetGender(int gender);
    void SetAppearance(CAppearance* a, int b, int c, int d);
};

class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCREATUREGENDER(int, int);
};

// FUNCTION: 0x0065A470
int ScriptCommand::SETCREATUREGENDER(int, int)
{
    int id;
    int gender;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&gender) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj == 0)
        return 0;
    CCCreature* creature = reinterpret_cast<CCCreature*>(obj->vf10());
    if (creature == 0)
        return 0;
    if (gender == creature->GetGender())
        return 0;
    CAppearance* app = new CAppearance();
    app->CopyFrom(creature->appearance);
    app->SetGender((unsigned char)gender);
    creature->SetAppearance(app, 0, 0, 0);
    creature->SetGender(gender);
    return 0;
}
