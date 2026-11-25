#include "CCCombatData.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "dao_vc8_intrin.h"
// Candidate for 0x006ABBF0 CCCreature::LeaveCombat.


#include "CDataArrays.h"



#include <stdlib.h>

// FUNCTION: 0x006ABBF0
void CCCreature::LeaveCombat()
{
    static int s_weaponSheatheDelayMinMs;
    static int s_weaponSheatheDelayMaxMs;

    combatData->attackTargetId = -1;
    bool humanoid = ForScript_IsHumanoid();
    if (humanoid) {
        CCCombatData* cd = combatData;
        unsigned char flag = cd->templateWeaponsDrawn;
        _ReadWriteBarrier();
        if (flag)
            return;
        if (cd->WeaponsDrawn() == 1)
        {
            if (movementController.state != 0)
            {
                if (!(unsigned char)IsAnimationActive(0x65))
                {
                    if (!(unsigned char)IsAnimationActive(0x6c))
                    {
                        PlayOverlayAnimation(0x6d, 0, 3.0f);
                        return;
                    }
                }
                return;
            }
            else
            {
                int minMs = s_weaponSheatheDelayMinMs;
                int delay = ((minMs <= 0) - 1) & minMs;
                int range = s_weaponSheatheDelayMaxMs - minMs;
                if (range > 0)
                    delay += rand() % range;
                CDataArrays* arr = new CDataArrays();
                arr->SetInteger(0, 0);
                arr->SetInteger(1, delay);
                QueueNewCommand(0x27, (int)arr, 0, 0, 0, 0, 0);
                return;
            }
        }
    } else {
        if (GetCurrentCommandType() == 0)
        {
            CDataArrays* arr = new CDataArrays();
            arr->SetInteger(0, 0x65);
            arr->SetInteger(3, 1);
            QueueNewCommand(0xe, (int)arr, 1, 1, 0, -1, 1);
            return;
        }
    }
    SetCombatTrees(0);
}

