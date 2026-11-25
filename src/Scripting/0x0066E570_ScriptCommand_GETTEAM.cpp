#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <math.h>
#include "ScriptArray.h"




class CCArea {
public:
    ScriptArray::ObjectArray* GetTeam(int teamId, int teamType);
};

class CCModule {
public:
    CCArea* CurrentArea();
};

class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;
extern int g_invalidTeamId;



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
                ScriptArray::ObjectArray* members = area->GetTeam(team, teamType);
                if (members)
                    param = new ScriptArray(members);
            }
        }
    }
    if (!param)
        param = new ScriptArray(ScriptArray::kObject);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return -638;
    if (param)
        delete param;
    return 0;
}
