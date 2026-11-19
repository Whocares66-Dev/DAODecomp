#include <windows.h>
#include <math.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushArray(int* param);
};

void* operator_new(unsigned int size);

class CCArea {
public:
    void* GetTeam(int teamId, int teamType);
};

class CCModule {
public:
    CCArea* CurrentArea();
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

class ScriptArray {
public:
    ScriptArray(void* objectVector);
    ScriptArray(int type);
    ~ScriptArray();
    int unk0;
    int unk4;
};

void operator_delete(void* p);

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern int g_invalidTeamId;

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
    int GETM2DAROWIDFROMROWINDEX(int, int);
    int GETTEAM(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066E570
int ScriptCommand::GETTEAM(int, int argc)
{
    int team = g_invalidTeamId;
    if (g_pVirtualMachine->StackPopInteger(&team) == 0)
        return -639;
    int teamType = 6;
    if (argc > 1) {
        if (g_pVirtualMachine->StackPopInteger(&teamType) == 0)
            return -639;
        double l = log((double)teamType);
        teamType = (int)(l / log(2.0)) + 1;
    }
    ScriptArray* param = 0;
    if (team != g_invalidTeamId) {
        CCModule* m = g_clientExoApp->GetModule();
        if (m) {
            CCArea* area = m->CurrentArea();
            if (area) {
                void* obj = area->GetTeam(team, teamType);
                if (obj)
                    param = new ScriptArray(obj);
            }
        }
    }
    if (!param)
        param = new ScriptArray(0x43);
    if (g_pVirtualMachine->StackPushArray((int*)param) == 0)
        return -638;
    if (param)
        delete param;
    return 0;
}
