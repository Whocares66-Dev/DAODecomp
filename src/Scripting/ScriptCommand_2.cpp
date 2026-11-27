#include "ScriptCommand.h"
#include "CCModule.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "CGameObject.h"
#include "CVirtualMachine.h"

class Opaque
{
public:
    void FUN_00681750(int, int);
};

// From src/Scripting/0x00658CC0_ScriptCommand_ENABLEEVENT.cpp
// FUNCTION: 0x00658CC0
int ScriptCommand::ENABLEEVENT(int, int)
{
    int objId;
    int enable;
    int event;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&enable) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&event) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            CCObject* r = (CCObject*)obj->vf18();
            r->SetEventEnabled(event, enable);
            return 0;
        }
        if (obj->typeId == 4) {
            Opaque* o = (Opaque*)obj->vf08();
            o->FUN_00681750(event, enable);
            return 0;
        }
        if (obj->typeId == 3) {
            CCModule* m = (CCModule*)obj->vf1C();
            m->SetEventEnabled(event, enable);
        }
    }
    return 0;
}
