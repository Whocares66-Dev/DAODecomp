#include <windows.h>
#include "ArrivalPoint.h"  // verified class header (tools/adopt.py)

namespace std {

}

class ArrivalPoint;

class CCModule {
public:
    bool ForScript_DoAreaTransition(ArrivalPoint* ap);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
};

__declspec(align(16)) 

class ScriptCommand {
public:
    int unk0;
    int mode;
    int unk8;
    int DOAREATRANSITION(int, int);
};

// FUNCTION: 0x0065F5F0
int ScriptCommand::DOAREATRANSITION(int, int)
{
    std::wstring s1;
    std::wstring s2;
    int r = 0;
    if (g_pVirtualMachine->StackPopString(&s1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s2) == 0)
        return -639;
    ArrivalPoint ap;

    ap.areaTag = s1;
    ap.waypointTag = s2;
    ap.flags7C = unk8;
    if (g_clientExoApp->GetModule() != 0)
        r = g_clientExoApp->GetModule()->ForScript_DoAreaTransition(&ap);
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return -638;
    return 0;
}




