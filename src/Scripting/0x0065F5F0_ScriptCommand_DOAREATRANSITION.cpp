#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "Math/Vector4f.h"
#include <windows.h>
#include "ArrivalPoint.h"  // verified class header (tools/adopt.py)

class ArrivalPoint;

class CCModule {
public:
    bool ForScript_DoAreaTransition(ArrivalPoint* ap);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

using Math::Vector4f;

__declspec(align(16)) 



// FUNCTION: 0x0065F5F0
int ScriptCommand::DOAREATRANSITION(int, int)
{
    ECBase::ECString s1;
    ECBase::ECString s2;
    int r = 0;
    if (g_pVirtualMachine->StackPopString(&s1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s2) == 0)
        return -639;
    ArrivalPoint ap;

    ap.areaTag = s1;
    ap.waypointTag = s2;
    ap.flags7C = selfId;
    if (g_clientExoApp->GetModule() != 0)
        r = g_clientExoApp->GetModule()->ForScript_DoAreaTransition(&ap);
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return -638;
    return 0;
}




