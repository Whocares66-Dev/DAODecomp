#include "CCItem.h"
// Candidate for 0x00753070 CCItem::GetMaxStackSize. Check: python tools/daocheck.py <this file>

#include "CRules.h"  // verified class header (tools/adopt.py)


extern CRules* g_rules;


// FUNCTION: 0x00753070
int CCItem::GetMaxStackSize()
{
    int local = 0;
    g_rules->GetInt(6, baseItemRow, 0x39974122, &local);
    return local;
}
