#include "CRules.h"  // verified class header (tools/adopt.py)

extern CRules* g_rules;

#include "CGameEffect.h"

// FUNCTION: 0x00A65260
int CGameEffect::GetEffectsTableInt(unsigned int columnHash, int defaultValue)
{
    if (g_rules != 0) {
        C2DASource* table = g_rules->gdaStore->FindTable(0x88);
        if (table != 0) {
            table->GetIntByRowId(effectType, columnHash, &defaultValue);
        }
    }
    return defaultValue;
}
