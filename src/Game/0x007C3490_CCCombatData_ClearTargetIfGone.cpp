#include "CClientExoApp.h"


#include "CCObject.h"


class CCCombatData {
public:
    int pad0;
    int attackTargetId;
    void ClearTargetIfGone();
};

// FUNCTION: 0x007C3490
void CCCombatData::ClearTargetIfGone()
{
    CCObject* target = (CCObject*)g_clientExoApp->GetObjectById(attackTargetId);
    if (target != 0 && target->ForScript_IsDead() != 1) {
        return;
    }
    attackTargetId = -1;
}
