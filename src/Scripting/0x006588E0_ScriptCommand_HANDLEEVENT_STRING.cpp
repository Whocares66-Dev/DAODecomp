#include "CCObject.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x006588E0
int ScriptCommand::HANDLEEVENT_STRING(int, int)
{
    CGameObject* o = 0;
    ECBase::ECString s;
    CScriptEvent* ev = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)(int*)&ev) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    o = (CGameObject*)g_clientExoApp->GetGameObjectById(selfId);
    if (o != 0) {
        if (o->vf18() != 0) {
            CCObject* obj = (CCObject*)o->vf18();
            if (s.size() == 0)
                s = obj->eventScriptName;
            obj->DeliverEventScript(ev, &s);
            ev = 0;
        } else if (o->objectType == 4) {
            CCArea* area = (CCArea*)o->vf08();
            if (s.size() == 0)
                s = area->eventScriptName;
            area->RunEventScript(ev, &s);
            ev = 0;
        } else if (o->objectType == 3) {
            CCModule* module = (CCModule*)o->vf1C();
            if (s.size() == 0)
                s = module->eventScriptName;
            module->RunEventScript(ev, &s, true);
            ev = 0;
        } else {
            if (ev) {
                delete ev;
                ev = 0;
            }
        }
    } else {
        if (ev) {
            delete ev;
            ev = 0;
        }
    }
    return 0;
}
