#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
#include "EC/WorldTimer.h"  // verified class header (tools/adopt.py)
#include "CClientExoApp.h"


class CCModule {
public:
    int pad0;
    SmartData::Attribute<unsigned int> field_0x4;
    void EventHandler(int type, unsigned int a2, CScriptEvent* p, int a4, unsigned int a5);
};



extern CClientExoApp* g_clientExoApp;

class WorldMap {
public:
    void RaisePostTransitionEvent();
};

// FUNCTION: 0x007008D0
void WorldMap::RaisePostTransitionEvent()
{
    CCModule* module = g_clientExoApp->GetModule();
    unsigned int target = module->field_0x4.Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x67;
    ev->target = target;
    int a;
    unsigned int b;
    g_clientExoApp->worldTimer->WorldTime(&a, &b);
    g_clientExoApp->GetModule()->EventHandler(10, target, ev, a, b);
}
