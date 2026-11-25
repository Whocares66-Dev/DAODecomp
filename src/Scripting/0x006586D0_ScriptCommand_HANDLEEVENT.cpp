#include "CCObject.h"
#include "CCArea.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x006586D0
int ScriptCommand::HANDLEEVENT(int, int)
{
    ECBase::ECString name;
    int zero = 0;
    CScriptEvent* ev;
    ev = (CScriptEvent*)zero;
    if (g_pVirtualMachine->StackPopEngineStructure(zero, (void**)&ev) == zero)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&name) == zero)
        return -639;
    ECBase::ECString script(name);
    int pos = script.find(L'.', zero);
    script = script.Left(pos);
    CGameObject* obj = g_clientExoApp->GetGameObjectById(selfId);

    if (obj != (CGameObject*)zero) {
        if (obj->vf18() != zero) {
            CCObject* o = (CCObject*)obj->vf18();
            if (script.size() == zero)
                script = o->eventScriptName;
            o->DeliverEventScript(ev, &script);
            ev = 0;
        } else if (obj->typeId == 4) {
            CCArea* a = (CCArea*)obj->vf08();
            if (script.size() == zero)
                script = a->eventScriptName;
            a->RunEventScript(ev, &script);
            ev = 0;
        } else if (obj->typeId == 3) {
            CCModule* m = (CCModule*)obj->vf1C();
            if (script.size() == zero)
                script = m->eventScriptName;
            m->RunEventScript(ev, &script, true);
            ev = 0;
        }
    }
    if (ev) { delete ev; ev = 0; }
    return 0;
}