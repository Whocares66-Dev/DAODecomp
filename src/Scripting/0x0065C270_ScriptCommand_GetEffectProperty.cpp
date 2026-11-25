#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CGameEffect.h"
#include "Stub.h"

// FUNCTION: 0x0065C270
int ScriptCommand::GetEffectProperty(int prop, int)
{
    CGameEffect* obj;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void**)&obj) == 0)
        return 0xfffffd81;
    int result = -1;
    if (obj != 0) {
        switch (prop) {
        case 0x25c:
            result = obj->effectType;
            break;
        case 0x260:
            result = obj->durationType;
            break;
        case 0x266:
            result = obj->id;
            break;
        case 0x26c:
            result = obj->abilityId;
            break;
        case 0x25d:
            result = ((Stub*)obj)->GetDword_0x3C();
            break;
        case 0x25f:
            result = obj->GetAnimation();
            break;
        case 0x264:
            result = obj->creatorId;
            break;
        }
    }
    if (prop != 0x264) {
        if (g_pVirtualMachine->StackPushInteger(result) == 0)
            return 0xfffffd82;
    } else {
        if (g_pVirtualMachine->StackPushObject(result) == 0)
            return 0xfffffd82;
    }
    if (obj != 0)
        delete obj;
    return 0;
}
