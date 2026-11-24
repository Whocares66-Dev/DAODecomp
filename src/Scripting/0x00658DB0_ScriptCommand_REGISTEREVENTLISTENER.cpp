#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

class CCObject {
public:
    void RegisterEventListener(unsigned int listener, int eventType);
};

class CCArea {
public:
    void RegisterEventListener(unsigned int listener, int eventType);
};

class CCModule {
public:
    void RegisterEventListener(unsigned int listener, int eventType);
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
    int RANDOM(int, int);
    int SETCONTROLLABLE(int, int);
    int SETROAMRADIUS(int, int);
    int GETITEMMATERIALPROGRESSION(int, int);
    int GETPREVIOUSCOMMAND(int, int);
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int GETCOMMANDBYINDEX(int, int);
    int SETWORLDMAPLOCATIONSTATUS(int, int);
    int PLAYOVERLAYANIMATION(int, int);
    int SETEVENTINTEGER(int, int);
    int SETCOMMANDFLOAT(int, int);
    int SETEVENTLOCATION(int, int);
    int SETEVENTSTRING(int, int);
    int SETEVENTRESOURCE(int, int);
    int SETLOCATION(int, int);
    int GETEVENTRESOURCE(int, int);
    int SETABILITYRESULT(int, int);
    int REGISTEREVENTLISTENER(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00658DB0
int ScriptCommand::REGISTEREVENTLISTENER(int, int)
{
    int objId;
    int listener;
    int eventType;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&listener) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&eventType) == 0)
        return -639;
    if (eventType == 0x15)
        return 0;
    if (eventType >= 0x69)
        return 0;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj == 0)
        return 0;
    if (obj->vf18() != 0) {
        CCObject* o = reinterpret_cast<CCObject*>(obj->vf18());
        o->RegisterEventListener(listener, eventType);
        return 0;
    }
    if (obj->objectType == 4) {
        CCArea* a = reinterpret_cast<CCArea*>(obj->vf08());
        a->RegisterEventListener(listener, eventType);
        return 0;
    }
    if (obj->objectType == 3) {
        CCModule* m = reinterpret_cast<CCModule*>(obj->vf1C());
        m->RegisterEventListener(listener, eventType);
    }
    return 0;
}
