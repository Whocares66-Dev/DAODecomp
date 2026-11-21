// Candidate for 0x007532A0 CCItem::GetPiercingType.

#include "CRules.h"  // verified class header (tools/adopt.py)


extern CRules* g_rules;

class CCItem {
public:
    int pad0[0x464 / 4];
    unsigned short baseItem;
    int GetPiercingType();
};

// FUNCTION: 0x007532A0
int CCItem::GetPiercingType()
{
    int result = 0;
    if (g_rules != 0)
    {
        g_rules->GetInt(6, baseItem, 0x97f088c1, &result);
    }
    return result;
}
