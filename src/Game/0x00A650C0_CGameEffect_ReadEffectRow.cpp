#include "CRules.h"  // verified class header (tools/adopt.py)

extern CRules* g_rules;

#include "CGameEffect.h"

// FUNCTION: 0x00A650C0
void CGameEffect::ReadEffectRow()
{
    C2DASource* table = g_rules->gdaStore->FindTable(0x88);
    if (table != 0 && effectType >= 0xc) {
        table->GetIntByRowId(effectType, 0x76e5bbcb, &animationPriority);
        table->GetIntByRowId(effectType, 0x43c8d895, &animation);
        table->GetIntByRowId(effectType, 0xd97c90c5, &flags);
    }
}
