#include "CCCombatData.h"
#include "CClientExoApp.h"


#include "CCObject.h"



// FUNCTION: 0x007C3490
void CCCombatData::ClearTargetIfGone()
{
    CCObject* target = (CCObject*)g_clientExoApp->GetObjectById(attackTargetId);
    if (target != 0 && target->ForScript_IsDead() != 1) {
        return;
    }
    attackTargetId = -1;
}
