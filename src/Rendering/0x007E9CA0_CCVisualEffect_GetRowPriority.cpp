// Candidate for 0x007E9CA0 CCVisualEffect::GetRowPriority.

#include "CRules.h"  // verified class header (tools/adopt.py)






extern CRules* g_rules;

class CCVisualEffect {
public:
    static int GetRowPriority(unsigned int rowId);
};

// FUNCTION: 0x007E9CA0
int CCVisualEffect::GetRowPriority(unsigned int rowId)  
{
    int result = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(8);
    if (table != 0) {
        table->GetIntByRowId(rowId, 0x76e5bbcb, &result);
    }
    return result;
}
