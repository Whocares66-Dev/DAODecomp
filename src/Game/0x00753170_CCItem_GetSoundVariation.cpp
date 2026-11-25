#include "CCItem.h"
// Candidate for 0x00753170 CCItem::GetSoundVariation.

#include "CRules.h"  // verified class header (tools/adopt.py)






extern CRules* g_rules;


// FUNCTION: 0x00753170
int CCItem::GetSoundVariation()
{
    int result = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(6);
    if (table != 0) {
        table->GetIntByRowId(baseItemRow, 0xec2488dc, &result);
    }
    return result;
}
