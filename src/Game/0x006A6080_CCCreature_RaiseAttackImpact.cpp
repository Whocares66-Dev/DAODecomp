// Candidate for 0x006A6080 CCCreature::RaiseAttackImpact. Check: python tools/daocheck.py <this file>
#include "CCItem.h"
#include "Equipment.h"
#include "CScriptEvent.h"
#include "AIMaster.h"
#include "CCCreature.h"
#include "CClientExoApp.h"

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x006A6080
void CCCreature::RaiseAttackImpact(void* swing, void* impact)
{
    if (swing == 0 || impact == 0 || *(int*)impact == 0)
        return;
    unsigned int id = CGameObject_data.Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x1d;
    ev->creator = id;
    ev->SetObject(0, id);
    ev->SetObject(1, *(int*)((char*)impact + 4));
    ev->target = *(unsigned int*)((char*)impact + 4);
    ev->SetInteger(0, *(int*)impact);
    ev->SetInteger(1, *(int*)((char*)impact + 8));
    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)CGameObject_data.Get(), (int)CGameObject_data.Get(), 10, (int)ev);
    if (*(int*)impact == 0 || *(int*)impact == 3)
        return;
    Equipment* eq = equipment.Get();
    CCItem* pc = eq->slots.ItemIn(0xd);
    if (pc == 0)
    {
        bool right = SwingIsMainHand(swing);
        eq = equipment.Get();
        pc = eq->slots.ItemIn(!right);
    }
    if (pc != 0)
        pc->QueueOnHitEvents((unsigned int)impact, CGameObject_data.Get());
    CCCreature* other = g_clientExoApp->GetCreatureById(*(unsigned int*)((char*)impact + 4));
    if (other != 0)
    {
        Equipment* oq = other->equipment.Get();
        CCItem* pc2 = oq->slots.ItemIn(4);
        if (pc2 != 0)
            pc2->QueueOnHitEvents((unsigned int)impact, *(unsigned int*)((char*)impact + 4));
    }
}