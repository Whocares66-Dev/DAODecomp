// Candidate for 0x006ABA40 CCCreature::EnterCombat.

#include "CCCombatData.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CDataArrays.h"
#include <stdlib.h>










// FUNCTION: 0x006ABA40
void CCCreature::EnterCombat()
{
    static int s_weaponDrawDelayMinMs = 0;
    static int s_weaponDrawDelayMaxMs = 0;
    if (ForScript_IsHumanoid())
    {
        if (!combatData->WeaponsDrawn())
        {
            if (GetCurrentCommandType() == 0)
            {
                int minMs = s_weaponDrawDelayMinMs;
                int delay = (minMs <= 0 ? 0 : -1) & minMs;
                int span = s_weaponDrawDelayMaxMs - minMs;
                if (span > 0)
                    delay += rand() % span;
                CDataArrays* arr = new CDataArrays();
                arr->SetInteger(0, 1);
                arr->SetInteger(1, delay);
                QueueNewCommand(0x27, (int)arr, 0, 0, 0, 0, 0);
            }
            else if (movementController.state != 0)
            {
                if (!(unsigned char)IsAnimationActive(100))
                {
                    if (!(unsigned char)IsAnimationActive(0x6d))
                        PlayOverlayAnimation(0x6c, 0, 3.0f);
                }
            }
        }
    }
    else
    {
        if (GetCurrentCommandType() == 0)
        {
            CDataArrays* arr = new CDataArrays();
            arr->SetInteger(0, 100);
            arr->SetInteger(3, 1);
            QueueNewCommand(0xe, (int)arr, 1, 1, 0, -1, 1);
            return;
        }
    }
    SetCombatTrees(1);
}


