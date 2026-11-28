#include "Orders.h"
#include "AIMaster.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CClientExoApp.h"
#include "CDataArrays.h"
#include "CRules.h"
#include "CScriptEvent.h"
#include "GroupHostility.h"

extern CRules *g_rules;

template <> bool ECBase::ECDynArray<int>::VectorContains(const int &value);

// FUNCTION: 0x007F6370
void Orders::OrderReceived(CCObject *param_1, unsigned param_2)
{
    CScriptEvent *ev = new CScriptEvent();
    ev->type = 0x5a;
    ev->creator = param_1->CGameObject_data.Get();
    ev->target = param_2;
    param_1->RunEventScript(ev);
}

// FUNCTION: 0x007F6410
void __stdcall Orders::Attack(int targetId, void *target)
{
    CCObject *obj = g_clientExoApp->GetCreatureById(targetId);
    if (obj != 0)
    {
        CDataArrays *arr = new CDataArrays();
        arr->SetObject(0, reinterpret_cast<int>(target));
        obj->QueuePlayerCommand(1, (int)arr, 1);
        Orders::OrderReceived(obj, reinterpret_cast<unsigned int>(target));
    }
}

// FUNCTION: 0x007F64C0
void __stdcall Orders::Talk(int creatureId, int targetId, int extra)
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
            creature->QueueStartConversation(targetId, 0, 0, reinterpret_cast<ECBase::ECString *>(extra));
            Orders::OrderReceived(creature, targetId);
        }
    }
}

// FUNCTION: 0x007F6550
void __stdcall Orders::UseObject(int a, int b, unsigned short c)
{
    if (b == -1)
    {
        return;
    }
    if (c == 4)
    {
        Orders::Attack(a, reinterpret_cast<void *>(b));
        return;
    }
    CCObject *obj = g_clientExoApp->GetCreatureById(a);
    if (obj == 0)
    {
        return;
    }
    CDataArrays *arr = new CDataArrays();
    arr->SetObject(0, b);
    arr->SetInteger(0, c);
    obj->QueuePlayerCommand(0x1f, (int)arr, 0);
    CScriptEvent *ev = new CScriptEvent();
    ev->type = 0x4e;
    ev->creator = a;
    ev->target = b;
    ev->SetInteger(0, c);
    obj->RunEventScript(ev);
    Orders::OrderReceived(obj, (unsigned)b);
}

// FUNCTION: 0x007F6690
void __stdcall Orders::UseAbility(unsigned int row, unsigned int creatureId, unsigned int itemId, void *target,
                                  Math::Vector4f *vec)
{
    if (row == 0)
        return;
    CCCreature *cr = g_clientExoApp->GetCreatureById(creatureId);
    if (cr == 0)
        return;
    if (cr->IsDead() == 1)
        return;
    Orders::OrderReceived(cr, reinterpret_cast<unsigned int>(target));
    CCCreatureStats *stats = cr->stats.Get();
    int tmp = row;
    if (stats->activeModalAbilities.VectorContains(tmp))
    {
        cr->SwitchModalAbilityOff(row);
        return;
    }
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    if (item != 0)
    {
        if (!cr->ForScript_CanUseItem(item))
            return;
    }
    int out = 0;
    if (g_rules->GetInt(1, row, 0x57119dc9, &out) && out != 0)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->SetInteger(0, row);
        ev->SetObject(0, itemId);
        ev->type = out;
        g_clientExoApp->aiMaster->DeliverNow(creatureId, creatureId, 10, ev);
    }
    else
    {
        CDataArrays *arr = new CDataArrays();
        arr->SetInteger(0, row);
        arr->SetObject(0, reinterpret_cast<int>(target));
        arr->SetObject(1, itemId);
        arr->SetVector(0, vec);
        cr->QueuePlayerCommand(0x19, (int)arr, 0);
    }
}
