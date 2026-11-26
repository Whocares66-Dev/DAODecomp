#include "SmartData/Attribute.h"
#include "CScriptEvent.h"
#include "CClientExoApp.h"
#include "AIMaster.h"






class CCModule {
public:
    int pad0;
    SmartData::Attribute<unsigned int> field_0x4;
};



extern CClientExoApp* g_clientExoApp;

class WorldMap {
public:
    void RaisePreTransitionEvent();
};

// FUNCTION: 0x00700830
void WorldMap::RaisePreTransitionEvent()
{
    CCModule* module = g_clientExoApp->GetModule();
    SmartData::Attribute<unsigned int>* attr = &module->field_0x4;
    unsigned int target = attr->Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x5c;
    ev->target = target;
    g_clientExoApp->aiMaster->DeliverNow(target, target, 10, ev);
}
