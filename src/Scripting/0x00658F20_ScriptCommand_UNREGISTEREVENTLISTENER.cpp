#include "CCObject.h"
#include "CCArea.h"
#include "CCModule.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"

// FUNCTION: 0x00658F20
int ScriptCommand::UNREGISTEREVENTLISTENER(int, int)
{
    int a;
    int b;
    int c;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(a);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            CCObject* o = (CCObject*)obj->vf18();
            o->UnregisterEventListener(b, c);
            return 0;
        }
        if (obj->objectType == 4) {
            CCArea* ar = (CCArea*)obj->vf08();
            ar->UnregisterEventListener(b, c);
            return 0;
        }
        if (obj->objectType == 3) {
            CCModule* m = (CCModule*)obj->vf1C();
            m->UnregisterEventListener((void*)b, c);
        }
    }
    return 0;
}
