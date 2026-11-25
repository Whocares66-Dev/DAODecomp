#include "CClientExoApp.h"
#include "CCObject.h"
#include "CGameEffect.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065D300
int ScriptCommand::EFFECTVISUALEFFECT(int, int)
{
    unsigned char durBytes[4];
    int value;
    float f;
    int abilityId;
    int creator;
    int objId;
    if (g_pVirtualMachine->StackPopObject(&creator) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int*)durBytes) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&abilityId) == 0)
        return -639;
    CGameEffect* e = new CGameEffect(4);
    if (e != 0) {
        e->durationType = durBytes[0];
        e->SetInteger(0, value);
        unsigned int dur;
        dur = (unsigned int)(f * 1000.0);
        e->duration = (int)dur;
        CGameEffect::SetCreatorFromObjectId(e, creator);
        e->abilityId = abilityId;
        CCObject* obj = g_clientExoApp->GetObjectById(objId);
        if (obj != 0) {
            obj->AddEffect(e);
            return 0;
        }
        delete e;
    }
    return 0;
}
