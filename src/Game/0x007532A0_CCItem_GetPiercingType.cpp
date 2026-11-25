#include "CCItem.h"
// Candidate for 0x007532A0 CCItem::GetPiercingType.

#include "CRules.h"  // verified class header (tools/adopt.py)


extern CRules* g_rules;


// FUNCTION: 0x007532A0
int CCItem::GetPiercingType()
{
    int result = 0;
    if (g_rules != 0)
    {
        g_rules->GetInt(6, baseItemRow, 0x97f088c1, &result);
    }
    return result;
}
