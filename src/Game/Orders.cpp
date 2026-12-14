#include "PCH/GamePCH.h"
#include "Orders.h"
#include "AIMaster.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CClientExoApp.h"
#include "CDataArrays.h"
#include "CRules.h"
#include "CScriptEvent.h"
#include "GroupHostility.h"
#include "Game/ScriptConstants.h"

extern CRules *g_rules;

// FUNCTION: 0x007F6370
void Orders::OrderReceived(CCObject *object, unsigned targetId)
{
    CScriptEvent *ev = new CScriptEvent();
    ev->type = ScriptConst::EVENT_TYPE_ON_ORDER_RECEIVED;
    ev->creator = object->CGameObject_data.Get();
    ev->target = targetId;
    object->RunEventScript(ev);
}

// FUNCTION: 0x007F6410
void Orders::Attack(int attackerId, int targetId)
{
    CCObject *obj = g_clientExoApp->GetCreatureById(attackerId);
    if (obj != 0)
    {
        CDataArrays *arr = new CDataArrays();
        arr->SetObject(0, targetId);
        obj->QueuePlayerCommand(ScriptConst::COMMAND_TYPE_ATTACK, arr, 1);
        Orders::OrderReceived(obj, targetId);
    }
}

// FUNCTION: 0x007F64C0
void Orders::Talk(int creatureId, int targetId, ECBase::ECString *conversation)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    CCCreature *target = g_clientExoApp->GetCreatureById(targetId);
    if (creature != 0 && target != 0)
    {
        if (g_clientExoApp->groupHostility->IsCreatureHostile(target, creature) == 0)
        {
            if (target->aiLevel == 0)
            {
                g_clientExoApp->aiMaster->ForScript_SetAILevel(target, 1);
            }
            creature->QueueStartConversation(targetId, 0, 0, conversation);
            Orders::OrderReceived(creature, targetId);
        }
    }
}

// FUNCTION: 0x007F6550
void Orders::UseObject(int creatureId, int targetId, unsigned short action)
{
    if (targetId == -1)
    {
        return;
    }
    if (action == ScriptConst::PLACEABLE_ACTION_DESTROY)
    {
        Attack(creatureId, targetId);
        return;
    }
    CCObject *obj = g_clientExoApp->GetCreatureById(creatureId);
    if (obj == 0)
    {
        return;
    }
    CDataArrays *arr = new CDataArrays();
    arr->SetObject(0, targetId);
    arr->SetInteger(0, action);
    obj->QueuePlayerCommand(ScriptConst::COMMAND_TYPE_USE_OBJECT, arr, 0);
    CScriptEvent *ev = new CScriptEvent();
    ev->type = ScriptConst::EVENT_TYPE_PLACEABLE_ONCLICK;
    ev->creator = creatureId;
    ev->target = targetId;
    ev->SetInteger(0, action);
    obj->RunEventScript(ev);
    Orders::OrderReceived(obj, (unsigned)targetId);
}

// FUNCTION: 0x007F6690
void Orders::UseAbility(unsigned int abilityId, unsigned int creatureId, unsigned int itemId, unsigned int targetId,
                        Math::Vector4f *vec)
{
    if (abilityId == 0)
        return;
    CCCreature *cr = g_clientExoApp->GetCreatureById(creatureId);
    if (cr == 0)
        return;
    if (cr->IsDead() == 1)
        return;
    Orders::OrderReceived(cr, targetId);
    CCCreatureStats *stats = cr->stats.Get();
    int tmp = abilityId;
    if (stats->activeModalAbilities.VectorContains(tmp))
    {
        cr->SwitchModalAbilityOff(abilityId);
        return;
    }
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    if (item != 0)
    {
        if (!cr->ForScript_CanUseItem(item))
            return;
    }
    int out = 0;
    if (g_rules->GetInt(1, abilityId, 0x57119dc9, &out) && out != 0)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->SetInteger(0, abilityId);
        ev->SetObject(0, itemId);
        ev->type = out;
        g_clientExoApp->aiMaster->DeliverNow(creatureId, creatureId, 10, ev);
    }
    else
    {
        CDataArrays *arr = new CDataArrays();
        arr->SetInteger(0, abilityId);
        arr->SetObject(0, targetId);
        arr->SetObject(1, itemId);
        arr->SetVector(0, vec);
        cr->QueuePlayerCommand(ScriptConst::COMMAND_TYPE_USE_ABILITY, arr, 0);
    }
}
