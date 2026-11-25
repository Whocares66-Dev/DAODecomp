#include "CCCreature.h"
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "AnimBase.h"
#include "CAppearance.h"

// FUNCTION: 0x006A6F60
void CCCreature::SetBodyOverlayWeightSlot1(float blend)
{
    if (animBase != 0)
    {
        float local = 0.0f;
        bool isT3 = false;
        if (!movementController.combatSpeed)
            isT3 = appearance->appearanceType == 3;
        if (isT3)
        {
            if (GetGender() == 1)
                local = CRules::GetGlobalFloat(0x14, 0x3fc13de1, 0.2f);
            else
                local = 0.1f;
        }
        animBase->weightRequests.SetRequest(1, 1, local, -1.0f);
    }
}