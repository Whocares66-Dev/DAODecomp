#include "CScriptEvent.h"
#include "CCCreature.h"
// Candidate for 0x006A4000 CCCreature::SignalAttackPending.

// FUNCTION: 0x006A4000
void CCCreature::SignalAttackPending(void* param)
{
    unsigned int id = CGameObject_data.Get();
    CScriptEvent* ev = new CScriptEvent();
    ev->creator = id;
    ev->type = 0x23;
    ev->SetInteger(0, 1);
    ev->SetInteger(1, 1);
    ev->SetObject(0, id);
    ev->SetObject(1, (int)param);
    RunEventScript(ev);
}