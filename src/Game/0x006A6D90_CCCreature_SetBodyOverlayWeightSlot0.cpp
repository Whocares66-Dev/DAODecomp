// Candidate for 0x006A6D90 CCCreature::SetBodyOverlayWeightSlot0.
#include "CCCreature.h"
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "CAppearance.h"
#include "AnimBase.h"
#include "Equipment.h"
#include "CCItem.h"

extern CRules* g_rules;

// FUNCTION: 0x006A6D90
void CCCreature::SetBodyOverlayWeightSlot0(float blend)
{
    if (animBase == 0)
        return;
    unsigned short ty = appearance->appearanceType;
    bool c = (ty == 3);
    bool bVar3 = c && (GetGender() == 2);
    bool bVar1 = movementController.combatSpeed;
    if (!bVar3)
    {
        Equipment* pEVar5 = equipment.Get();
        CCItem* iVar6 = pEVar5->slots.ItemIn(4);
        bool bOk = true;
        if (iVar6 != 0)
        {
            ECBase::ECString local_2c;
            unsigned short u = iVar6->baseItemRow;
            g_rules->GetString(6, u, 0x543cc507, &local_2c);
            if (local_2c.size() != 0 && !bVar1)
            {
                animBase->SetWeightRequest(0, 1, CRules::GetGlobalFloat(0x13, 0x3fc13de1, 0.1f), blend);
                bOk = false;
            }
        }
        if (!bOk)
            return;
        animBase->weightRequests.SetRequest(0, 1, 0.0f, blend);
    }
    else
    {
        Equipment* pEVar5 = equipment.Get();
        CCItem* iVar6 = pEVar5->slots.ItemIn(4);
        float local_30 = 0.0f;
        if (!bVar1 && iVar6 != 0)
        {
            int uVar2 = iVar6->baseItemRow;
            if (uVar2 >= 9)
            {
                if (uVar2 > 11)
                {
                    if (uVar2 == 12)
                        local_30 = 0.2f;
                    else
                        local_30 = 0.1f;
                }
                else
                    local_30 = 0.15f;
            }
            else
                local_30 = 0.1f;
        }
        animBase->weightRequests.SetRequest(0, 1, local_30, blend);
    }
}